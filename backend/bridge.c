#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <io.h>
#define DUP _dup
#define DUP2 _dup2
#define CLOSE _close
#define FILENO _fileno
#define NULL_DEVICE "NUL"
#else
#include <unistd.h>
#define DUP dup
#define DUP2 dup2
#define CLOSE close
#define FILENO fileno
#define NULL_DEVICE "/dev/null"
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
    return strtoll(p + 1, NULL, 10);
}

static u64 json_get_u64(const char *src, const char *key, u64 def_val) {
    char pattern[128];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *p = strstr(src, pattern);
    if (!p) return def_val;
    p = strchr(p + strlen(pattern), ':');
    if (!p) return def_val;
    return strtoull(p + 1, NULL, 10);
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

int main(void) {
    char *json = read_all_stdin();
    if (!json || strlen(json) == 0) {
        fprintf(stderr, "Empty input\n");
        free(json);
        return 1;
    }

    UETXL_Desc desc = {
        .room_num       = (i32)json_get_i64(json, "room_num", 0),
        .teacher_num    = (i32)json_get_i64(json, "teacher_num", 0),
        .course_num     = (i32)json_get_i64(json, "course_num", 0),
        .cohort_num     = (i32)json_get_i64(json, "cohort_num", 0),
        .period_per_day = (i32)json_get_i64(json, "period_per_day", 4),
        .day_num        = (i32)json_get_i64(json, "day_num", 6),
    };

    uetxl_init(desc);

    char obj[4096];
    const char *cur;

    cur = find_array_start(json, "rooms");
    if (cur) {
        while ((cur = next_object(cur, obj, sizeof(obj))) != NULL) {
            RoomDef r = {0};
            r.id = json_get_i64(obj, "id", 0);
            json_get_str(obj, "name", r.name, sizeof(r.name));
            r.type = (ROOM_TYPE)json_get_i64(obj, "type", ROOM_TYPE_NORMAL);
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
            t.max_period_per_day = (i32)json_get_i64(obj, "max_period_per_day", 2);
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
            c.teacher_idx = (i32)json_get_i64(obj, "teacher_idx", 0);
            c.required_room_mask = json_get_u64(obj, "required_room_mask", ROOM_TYPE_NORMAL);
            c.unavailable_period_mask = json_get_u64(obj, "unavailable_period_mask", 0);
            c.flags = json_get_u64(obj, "flags", COURSE_FLAG_NORMAL);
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

            i32 clist[256];
            i32 ccount = 0;
            const char *arr = find_array_start(obj, "course_list");
            if (arr) {
                arr++;
                while (*arr && *arr != ']') {
                    if ((*arr >= '0' && *arr <= '9') || *arr == '-') {
                        clist[ccount++] = (i32)strtol(arr, (char **)&arr, 10);
                    } else {
                        arr++;
                    }
                }
            }
            ch.course_num = ccount;
            i32 idx = uetxl_add_cohort(ch);
            if (ccount > 0) {
                uetxl_set_cohort_course_list(idx, clist);
            }
        }
    }

    fflush(stdout);
    int saved_stdout = DUP(FILENO(stdout));
    FILE *nul_fp = fopen(NULL_DEVICE, "w");
    if (nul_fp) {
        DUP2(FILENO(nul_fp), FILENO(stdout));
    }
    uetxl_solve();
    handle_cal_timetable_penalty();
    fflush(stdout);
    if (nul_fp) {
        DUP2(saved_stdout, FILENO(stdout));
        fclose(nul_fp);
    }
    if (saved_stdout >= 0) {
        CLOSE(saved_stdout);
    }

    Timetable tt = uetxl_get_timetable();
    f32 penalty = 0.0f;

    printf("{\n");
    printf("  \"penalty\": %.2f,\n", penalty);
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

    uetxl_destroy();
    free(json);
    return 0;
}