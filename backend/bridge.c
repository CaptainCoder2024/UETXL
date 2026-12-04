#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <io.h>
#define DUP _dup
#define DUP2 _dup2
#define CLOSE _close
#define FILENO _fileno
#else
#include <unistd.h>
#define DUP dup
#define DUP2 dup2
#define CLOSE close
#define FILENO fileno
#endif

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

typedef struct {
    u64 total_penalty;

    // Đếm số trường hợp / vi phạm tương ứng từng loại penalty
    u64 teacher_same_period_count;          // GV trùng ca
    u64 teacher_unavailable_count;          // GV vào ca bận
    u64 teacher_over_max_daily_count;       // GV vượt số ca/ngày
    u64 room_same_period_count;             // Phòng trùng ca
    u64 room_unavailable_count;             // Phòng vào ca bận
    u64 room_over_capacity_count;           // Phòng quá sức chứa
    u64 course_wrong_room_count;            // Môn sai loại phòng
    u64 course_unavailable_count;           // Môn vào ca bận
    u64 cohort_same_period_count;           // Lớp (cohort) / môn trùng ca cùng lớp

    u64 important_course_out_period_count;  // Môn trọng tâm xếp ngoài ca trọng điểm
    u64 normal_course_out_period_count;     // Môn thường xếp ngoài ca trọng điểm
    u64 elective_in_important_period_count; // Môn tự chọn xếp vào ca trọng điểm

    u64 cohort_large_gap_count;             // Lớp có khoảng trống ca lớn trong ngày
    u64 cohort_large_continuous_count;      // Lớp học liên tiếp nhiều ca trong ngày
    u64 teacher_large_gap_count;            // GV có khoảng trống ca lớn trong ngày
    u64 teacher_large_continuous_count;     // GV dạy liên tiếp nhiều ca trong ngày
} TimetableStats;

static char *read_all_stdin(void) {
    size_t cap = 65536;
    size_t len = 0;
    char *buf = (char *)malloc(cap);
    if (!buf) return NULL;
    int c;
    while ((c = getchar()) != EOF) {
        if (len + 1 >= cap) {
            cap *= 2;
            char *next = (char *)realloc(buf, cap);
            if (!next) {
                free(buf);
                return NULL;
            }
            buf = next;
        }
        buf[len++] = (char)c;
    }
    buf[len] = '\0';
    return buf;
}

static i64 json_get_i64(const char *src, const char *key, i64 def_val) {
    char pattern[128];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *p = strstr(src, pattern);
    if (!p) return def_val;
    p = strchr(p + strlen(pattern), ':');
    if (!p) return def_val;
    p++;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    if (*p == '\0') return def_val;
    return strtoll(p, NULL, 10);
}

static u64 json_get_u64(const char *src, const char *key, u64 def_val) {
    char pattern[128];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *p = strstr(src, pattern);
    if (!p) return def_val;
    p = strchr(p + strlen(pattern), ':');
    if (!p) return def_val;
    p++;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    if (*p == '\0') return def_val;
    return strtoull(p, NULL, 10);
}

static void json_get_str(const char *src, const char *key, char *out, size_t max_len) {
    out[0] = '\0';
    char pattern[128];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *p = strstr(src, pattern);
    if (!p) return;
    p = strchr(p + strlen(pattern), ':');
    if (!p) return;
    p = strchr(p, '"');
    if (!p) return;
    p++;
    const char *end = strchr(p, '"');
    if (!end) return;
    size_t n = (size_t)(end - p);
    if (n >= max_len) n = max_len - 1;
    memcpy(out, p, n);
    out[n] = '\0';
}

static const char *find_array_start(const char *src, const char *key) {
    char pattern[128];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *p = strstr(src, pattern);
    if (!p) return NULL;
    return strchr(p, '[');
}

static const char *next_object(const char *cursor, char *obj_buf, size_t max_len) {
    while (*cursor && *cursor != '{' && *cursor != ']') cursor++;
    if (*cursor != '{') return NULL;
    int depth = 0;
    const char *start = cursor;
    while (*cursor) {
        if (*cursor == '{') depth++;
        else if (*cursor == '}') {
            depth--;
            if (depth == 0) {
                size_t n = (size_t)(cursor - start + 1);
                if (n >= max_len) n = max_len - 1;
                memcpy(obj_buf, start, n);
                obj_buf[n] = '\0';
                return cursor + 1;
            }
        }
        cursor++;
    }
    return NULL;
}

static i32 parse_int_array(const char *src, const char *key, i32 *out, i32 max_items) {
    i32 count = 0;
    const char *arr = find_array_start(src, key);
    if (!arr) return 0;
    arr++;
    while (*arr && *arr != ']' && count < max_items) {
        if ((*arr >= '0' && *arr <= '9') || *arr == '-') {
            out[count++] = (i32)strtol(arr, (char **)&arr, 10);
        } else {
            arr++;
        }
    }
    return count;
}

static void check_day_mask_stats(u64 day_mask,
                                 i32 gap_threshold,
                                 i32 cont_threshold,
                                 u64 gap_penalty,
                                 u64 cont_penalty,
                                 u64 *gap_cnt_out,
                                 u64 *cont_cnt_out,
                                 u64 *total_penalty_out) {
    if (day_mask == 0) return;

    i32 first = __builtin_ctzll(day_mask);
    i32 last  = 63 - __builtin_clzll(day_mask);

    i32 cur_gap = 0;
    for (i32 p = first + 1; p < last; p++) {
        if (((day_mask >> p) & 1ULL) == 0) {
            cur_gap++;
            if (cur_gap >= gap_threshold) {
                (*gap_cnt_out)++;
                *total_penalty_out += gap_penalty;
                break;
            }
        } else {
            cur_gap = 0;
        }
    }

    i32 cur_cont = 0;
    for (i32 p = first; p <= last; p++) {
        if (((day_mask >> p) & 1ULL) != 0) {
            cur_cont++;
            if (cur_cont >= cont_threshold) {
                (*cont_cnt_out)++;
                *total_penalty_out += cont_penalty;
                break;
            }
        } else {
            cur_cont = 0;
        }
    }
}

static TimetableStats analyze_timetable(Timetable tt, UETXL_Desc desc, u64 imp_mask) {
    TimetableStats st = {0};

    i32 p_num = desc.period_per_day * desc.day_num;
    i32 d_num = desc.day_num;
    i32 t_num = desc.teacher_num;
    i32 r_num = desc.room_num;
    i32 c_num = desc.course_num;
    i32 ch_num = desc.cohort_num;

    i32 *t_on_p  = (i32 *)calloc((size_t)(t_num * p_num), sizeof(i32));
    i32 *r_on_p  = (i32 *)calloc((size_t)(r_num * p_num), sizeof(i32));
    i32 *ch_on_p = (i32 *)calloc((size_t)(ch_num * p_num), sizeof(i32));
    i32 *t_in_d  = (i32 *)calloc((size_t)(t_num * d_num), sizeof(i32));
    u64 *ch_mask = (u64 *)calloc((size_t)(ch_num * d_num), sizeof(u64));
    u64 *t_mask  = (u64 *)calloc((size_t)(t_num * d_num), sizeof(u64));

    for (i32 i = 0; i < tt.len; i++) {
        TimetableEntry e = tt.list[i];
        if (e.course_idx < 0 || e.course_idx >= c_num) continue;
        if (e.room_idx < 0 || e.room_idx >= r_num) continue;
        if (e.period < 0 || e.period >= p_num) continue;

        CourseDef c  = uetxl_get_course(e.course_idx);
        RoomDef r    = uetxl_get_room(e.room_idx);
        i32 t_idx    = c.teacher_idx;
        i32 ch_idx   = c.cohort_idx;
        i32 day      = uetxl_get_day_from_period(e.period);
        i32 p_in_day = uetxl_get_period_idx_in_day(e.period);

        if (t_idx >= 0 && t_idx < t_num) {
            t_on_p[t_idx * p_num + e.period]++;
            t_in_d[t_idx * d_num + day]++;
            t_mask[t_idx * d_num + day] |= (1ULL << p_in_day);
        }
        if (r_num > 0) {
            r_on_p[e.room_idx * p_num + e.period]++;
        }
        if (ch_idx >= 0 && ch_idx < ch_num) {
            ch_on_p[ch_idx * p_num + e.period]++;
            ch_mask[ch_idx * d_num + day] |= (1ULL << p_in_day);
        }
    }

    for (i32 i = 0; i < tt.len; i++) {
        TimetableEntry e = tt.list[i];
        if (e.course_idx < 0 || e.course_idx >= c_num) continue;
        if (e.room_idx < 0 || e.room_idx >= r_num) continue;
        if (e.period < 0 || e.period >= p_num) continue;

        CourseDef c  = uetxl_get_course(e.course_idx);
        RoomDef r    = uetxl_get_room(e.room_idx);
        i32 t_idx    = c.teacher_idx;
        i32 ch_idx   = c.cohort_idx;
        i32 day      = uetxl_get_day_from_period(e.period);

        if (t_idx >= 0 && t_idx < t_num) {
            TeacherDef t = uetxl_get_teacher(t_idx);
            i32 max_ppd = t.max_period_per_day > 0 ? t.max_period_per_day : desc.period_per_day;

            if (t_on_p[t_idx * p_num + e.period] > 1) {
                st.teacher_same_period_count++;
                st.total_penalty += desc.penalty_teacher_on_same_period;
            }
            if (((t.unavailable_period_mask >> e.period) & 1ULL) != 0) {
                st.teacher_unavailable_count++;
                st.total_penalty += desc.penalty_teacher_on_unavailable;
            }
            if (t_in_d[t_idx * d_num + day] > max_ppd) {
                st.teacher_over_max_daily_count++;
                st.total_penalty += desc.penalty_teacher_over_max_daily;
            }
        }

        if (r_on_p[e.room_idx * p_num + e.period] > 1) {
            st.room_same_period_count++;
            st.total_penalty += desc.penalty_room_on_same_period;
        }
        if (((r.unavailable_period_mask >> e.period) & 1ULL) != 0) {
            st.room_unavailable_count++;
            st.total_penalty += desc.penalty_room_on_unavailable;
        }
        if (c.student_num > r.student_cap) {
            st.room_over_capacity_count++;
            st.total_penalty += desc.penalty_room_over_capacity;
        }

        if (c.required_room_mask != 0 && (c.required_room_mask & (u64)r.type) == 0) {
            st.course_wrong_room_count++;
            st.total_penalty += desc.penalty_course_at_wrong_room;
        }
        if (((c.unavailable_period_mask >> e.period) & 1ULL) != 0) {
            st.course_unavailable_count++;
            st.total_penalty += desc.penalty_course_on_unavailable;
        }

        if (ch_idx >= 0 && ch_idx < ch_num && ch_on_p[ch_idx * p_num + e.period] > 1) {
            st.cohort_same_period_count++;
            st.total_penalty += desc.penalty_cohort_courses_on_same_period;
        }

        bool is_imp = ((imp_mask >> e.period) & 1ULL) != 0;
        if (!is_imp) {
            if ((c.flags & COURSE_FLAG_IMPORTANT) != 0) {
                st.important_course_out_period_count++;
                st.total_penalty += desc.penalty_important_course_out_important_period;
            }
            if ((c.flags & COURSE_FLAG_NORMAL) != 0) {
                st.normal_course_out_period_count++;
                st.total_penalty += desc.penalty_normal_course_out_important_period;
            }
        } else {
            if ((c.flags & COURSE_FLAG_ELECTIVE) != 0) {
                st.elective_in_important_period_count++;
                st.total_penalty += desc.penalty_elective_in_important_period;
            }
        }
    }

    for (i32 ch = 0; ch < ch_num; ch++) {
        for (i32 d = 0; d < d_num; d++) {
            check_day_mask_stats(ch_mask[ch * d_num + d],
                                 desc.solver_large_gap_period_num,
                                 desc.solver_large_continuous_period_num,
                                 desc.penalty_cohort_large_idle_gap_in_day,
                                 desc.penalty_cohort_large_continuous_period_in_day,
                                 &st.cohort_large_gap_count,
                                 &st.cohort_large_continuous_count,
                                 &st.total_penalty);
        }
    }

    for (i32 t = 0; t < t_num; t++) {
        for (i32 d = 0; d < d_num; d++) {
            check_day_mask_stats(t_mask[t * d_num + d],
                                 desc.solver_large_gap_period_num,
                                 desc.solver_large_continuous_period_num,
                                 desc.penalty_teacher_large_idle_gap_in_day,
                                 desc.penalty_teacher_large_continuous_period_in_day,
                                 &st.teacher_large_gap_count,
                                 &st.teacher_large_continuous_count,
                                 &st.total_penalty);
        }
    }

    free(t_on_p);
    free(r_on_p);
    free(ch_on_p);
    free(t_in_d);
    free(ch_mask);
    free(t_mask);

    return st;
}

int main(void) {
    fflush(stdout);
    fflush(stderr);
    int real_stdout_fd = DUP(FILENO(stdout));
    if (real_stdout_fd >= 0) {
        DUP2(FILENO(stderr), FILENO(stdout));
    }
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);

    char *json = read_all_stdin();
    if (!json || strlen(json) == 0) {
        fprintf(stderr, "Empty JSON input\n");
        free(json);
        if (real_stdout_fd >= 0) CLOSE(real_stdout_fd);
        return 1;
    }

    i32 room_num       = (i32)json_get_i64(json, "room_num", 0);
    i32 teacher_num    = (i32)json_get_i64(json, "teacher_num", 0);
    i32 course_num     = (i32)json_get_i64(json, "course_num", 0);
    i32 cohort_num     = (i32)json_get_i64(json, "cohort_num", 0);
    i32 period_per_day = (i32)json_get_i64(json, "period_per_day", 4);
    i32 day_num        = (i32)json_get_i64(json, "day_num", 6);

    if (room_num <= 0 || teacher_num <= 0 || course_num <= 0 || cohort_num <= 0) {
        fprintf(stderr, "Invalid counts: room_num, teacher_num, course_num, cohort_num must all be > 0\n");
        free(json);
        if (real_stdout_fd >= 0) CLOSE(real_stdout_fd);
        return 1;
    }

    UETXL_Desc desc = {0};
    uetxl_set_desc_with_default_params(&desc);

    desc.room_num       = room_num;
    desc.teacher_num    = teacher_num;
    desc.course_num     = course_num;
    desc.cohort_num     = cohort_num;
    desc.period_per_day = period_per_day > 0 ? period_per_day : 4;
    desc.day_num        = day_num > 0 ? day_num : 6;

    desc.penalty_teacher_on_same_period        = json_get_u64(json, "penalty_teacher_on_same_period", desc.penalty_teacher_on_same_period);
    desc.penalty_teacher_on_unavailable        = json_get_u64(json, "penalty_teacher_on_unavailable", desc.penalty_teacher_on_unavailable);
    desc.penalty_teacher_over_max_daily        = json_get_u64(json, "penalty_teacher_over_max_daily", desc.penalty_teacher_over_max_daily);
    desc.penalty_room_on_same_period           = json_get_u64(json, "penalty_room_on_same_period", desc.penalty_room_on_same_period);
    desc.penalty_room_on_unavailable           = json_get_u64(json, "penalty_room_on_unavailable", desc.penalty_room_on_unavailable);
    desc.penalty_room_over_capacity            = json_get_u64(json, "penalty_room_over_capacity", desc.penalty_room_over_capacity);
    desc.penalty_course_at_wrong_room          = json_get_u64(json, "penalty_course_at_wrong_room", desc.penalty_course_at_wrong_room);
    desc.penalty_course_on_unavailable         = json_get_u64(json, "penalty_course_on_unavailable", desc.penalty_course_on_unavailable);
    desc.penalty_cohort_courses_on_same_period = json_get_u64(json, "penalty_cohort_courses_on_same_period", desc.penalty_cohort_courses_on_same_period);

    desc.penalty_important_course_out_important_period = json_get_u64(json, "penalty_important_course_out_important_period", desc.penalty_important_course_out_important_period);
    desc.penalty_normal_course_out_important_period    = json_get_u64(json, "penalty_normal_course_out_important_period", desc.penalty_normal_course_out_important_period);
    desc.penalty_elective_in_important_period          = json_get_u64(json, "penalty_elective_in_important_period", desc.penalty_elective_in_important_period);

    desc.penalty_cohort_large_idle_gap_in_day           = json_get_u64(json, "penalty_cohort_large_idle_gap_in_day", desc.penalty_cohort_large_idle_gap_in_day);
    desc.penalty_cohort_large_continuous_period_in_day  = json_get_u64(json, "penalty_cohort_large_continuous_period_in_day", desc.penalty_cohort_large_continuous_period_in_day);
    desc.penalty_teacher_large_idle_gap_in_day          = json_get_u64(json, "penalty_teacher_large_idle_gap_in_day", desc.penalty_teacher_large_idle_gap_in_day);
    desc.penalty_teacher_large_continuous_period_in_day = json_get_u64(json, "penalty_teacher_large_continuous_period_in_day", desc.penalty_teacher_large_continuous_period_in_day);

    i32 max_iter = (i32)json_get_i64(json, "solver_max_iter_num", desc.solver_max_iter_num);
    i32 tenure   = (i32)json_get_i64(json, "solver_tabu_tenure", desc.solver_tabu_tenure);
    u64 seed     = json_get_u64(json, "solver_seed", desc.solver_seed);
    i32 gap_p    = (i32)json_get_i64(json, "solver_large_gap_period_num", desc.solver_large_gap_period_num);
    i32 cont_p   = (i32)json_get_i64(json, "solver_large_continuous_period_num", desc.solver_large_continuous_period_num);

    if (max_iter > 0) desc.solver_max_iter_num = max_iter;
    if (tenure >= 0) desc.solver_tabu_tenure = tenure;
    if (seed > 0) desc.solver_seed = seed;
    if (gap_p > 0 && gap_p <= desc.period_per_day) desc.solver_large_gap_period_num = gap_p;
    if (cont_p > 0 && cont_p <= desc.period_per_day) desc.solver_large_continuous_period_num = cont_p;

    uetxl_init(desc);

    u64 imp_mask = 0;
    i32 imp_periods[64];
    i32 imp_count = parse_int_array(json, "important_periods", imp_periods, 64);
    for (i32 i = 0; i < imp_count; i++) {
        if (imp_periods[i] >= 0 && imp_periods[i] < desc.day_num * desc.period_per_day) {
            uetxl_set_important_period(imp_periods[i]);
            imp_mask |= (1ULL << imp_periods[i]);
        }
    }

    char obj[4096];
    const char *cur;

    cur = find_array_start(json, "rooms");
    if (cur) {
        while ((cur = next_object(cur, obj, sizeof(obj))) != NULL) {
            RoomDef r = {0};
            r.id = json_get_i64(obj, "id", 0);
            json_get_str(obj, "name", r.name, sizeof(r.name));
            i64 rtype = json_get_i64(obj, "type", ROOM_TYPE_NORMAL);
            r.type = (ROOM_TYPE)(rtype != 0 ? rtype : ROOM_TYPE_NORMAL);
            r.student_cap = (i32)json_get_i64(obj, "student_cap", 50);
            r.unavailable_period_mask = json_get_u64(obj, "unavailable_period_mask", 0);
            uetxl_add_room(r);
        }
    }

    cur = find_array_start(json, "teachers");
    if (cur) {
        while ((cur = next_object(cur, obj, sizeof(obj))) != NULL) {
            TeacherDef t = {0};
            t.id = json_get_i64(obj, "id", 0);
            json_get_str(obj, "name", t.name, sizeof(t.name));
            t.max_period_per_day = (i32)json_get_i64(obj, "max_period_per_day", 0);
            t.unavailable_period_mask = json_get_u64(obj, "unavailable_period_mask", 0);
            uetxl_add_teacher(t);
        }
    }

    cur = find_array_start(json, "courses");
    if (cur) {
        while ((cur = next_object(cur, obj, sizeof(obj))) != NULL) {
            CourseDef c = {0};
            c.id = json_get_i64(obj, "id", 0);
            json_get_str(obj, "name", c.name, sizeof(c.name));
            c.lecture_idx = (i32)json_get_i64(obj, "lecture_idx", 0);
            c.teacher_idx = (i32)json_get_i64(obj, "teacher_idx", 0);
            c.required_room_mask = json_get_u64(obj, "required_room_mask", ROOM_TYPE_NORMAL);
            c.unavailable_period_mask = json_get_u64(obj, "unavailable_period_mask", 0);
            u64 flags = json_get_u64(obj, "flags", COURSE_FLAG_NORMAL);
            c.flags = flags != 0 ? flags : COURSE_FLAG_NORMAL;
            c.student_num = (i32)json_get_i64(obj, "student_num", 50);
            uetxl_add_course(c);
        }
    }

    cur = find_array_start(json, "cohorts");
    if (cur) {
        while ((cur = next_object(cur, obj, sizeof(obj))) != NULL) {
            CohortDef ch = {0};
            ch.id = json_get_i64(obj, "id", 0);
            json_get_str(obj, "name", ch.name, sizeof(ch.name));
            ch.student_num = (i32)json_get_i64(obj, "student_num", 40);

            i32 clist[512];
            i32 ccount = parse_int_array(obj, "course_list", clist, 512);
            if (ccount <= 0) {
                fprintf(stderr, "Cohort '%s' must have course_num > 0\n", ch.name);
                free(json);
                if (real_stdout_fd >= 0) CLOSE(real_stdout_fd);
                return 1;
            }

            ch.course_num = ccount;
            i32 idx = uetxl_add_cohort(ch);
            uetxl_set_cohort_course_list(idx, clist);
        }
    }

    uetxl_solve();
    Timetable tt = uetxl_get_timetable();
    TimetableStats st = analyze_timetable(tt, desc, imp_mask);

    fflush(stdout);
    fflush(stderr);
    if (real_stdout_fd >= 0) {
        DUP2(real_stdout_fd, FILENO(stdout));
        CLOSE(real_stdout_fd);
    }

    printf("{\n");
    printf("  \"penalty\": %llu,\n", (unsigned long long)st.total_penalty);
    printf("  \"stats\": {\n");
    printf("    \"teacher_same_period\": %llu,\n", (unsigned long long)st.teacher_same_period_count);
    printf("    \"teacher_on_unavailable\": %llu,\n", (unsigned long long)st.teacher_unavailable_count);
    printf("    \"teacher_over_max_daily\": %llu,\n", (unsigned long long)st.teacher_over_max_daily_count);
    printf("    \"room_same_period\": %llu,\n", (unsigned long long)st.room_same_period_count);
    printf("    \"room_on_unavailable\": %llu,\n", (unsigned long long)st.room_unavailable_count);
    printf("    \"room_over_capacity\": %llu,\n", (unsigned long long)st.room_over_capacity_count);
    printf("    \"course_at_wrong_room\": %llu,\n", (unsigned long long)st.course_wrong_room_count);
    printf("    \"course_on_unavailable\": %llu,\n", (unsigned long long)st.course_unavailable_count);
    printf("    \"cohort_courses_on_same_period\": %llu,\n", (unsigned long long)st.cohort_same_period_count);
    printf("    \"important_course_out_important_period\": %llu,\n", (unsigned long long)st.important_course_out_period_count);
    printf("    \"normal_course_out_important_period\": %llu,\n", (unsigned long long)st.normal_course_out_period_count);
    printf("    \"elective_in_important_period\": %llu,\n", (unsigned long long)st.elective_in_important_period_count);
    printf("    \"cohort_large_idle_gap_in_day\": %llu,\n", (unsigned long long)st.cohort_large_gap_count);
    printf("    \"cohort_large_continuous_period_in_day\": %llu,\n", (unsigned long long)st.cohort_large_continuous_count);
    printf("    \"teacher_large_idle_gap_in_day\": %llu,\n", (unsigned long long)st.teacher_large_gap_count);
    printf("    \"teacher_large_continuous_period_in_day\": %llu\n", (unsigned long long)st.teacher_large_continuous_count);
    printf("  },\n");
    printf("  \"entries\": [\n");
    for (i32 i = 0; i < tt.len; i++) {
        TimetableEntry e = tt.list[i];
        i32 d = uetxl_get_day_from_period(e.period);
        i32 p = uetxl_get_period_idx_in_day(e.period);
        printf("    {\"course_idx\": %d, \"room_idx\": %d, \"period\": %d, \"day\": %d, \"period_in_day\": %d}%s\n",
               e.course_idx, e.room_idx, e.period, d, p, (i + 1 < tt.len) ? "," : "");
    }
    printf("  ]\n");
    printf("}\n");
    fflush(stdout);

    uetxl_destroy();
    free(json);
    return 0;
}