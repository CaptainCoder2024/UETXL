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

int main(void) {
    // Lưu stdout gốc để dành in JSON ở cuối, còn printf trong lúc chạy sẽ ra console (stderr)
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

    // Đọc các cấu hình penalty nếu có truyền trong input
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

    // Đọc cấu hình solver nếu có truyền trong input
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

    i32 imp_periods[64];
    i32 imp_count = parse_int_array(json, "important_periods", imp_periods, 64);
    for (i32 i = 0; i < imp_count; i++) {
        if (imp_periods[i] >= 0 && imp_periods[i] < desc.day_num * desc.period_per_day) {
            uetxl_set_important_period(imp_periods[i]);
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

    // Khôi phục stdout thật để xuất JSON kết quả sạch sẽ
    fflush(stdout);
    fflush(stderr);
    if (real_stdout_fd >= 0) {
        DUP2(real_stdout_fd, FILENO(stdout));
        CLOSE(real_stdout_fd);
    }

    // Output JSON chuẩn cho backend/server.py
    printf("{\n");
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