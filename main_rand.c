#include <stdio.h>
#include <stdlib.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

// Deterministic xorshift32 PRNG
static u32 _rng_state = 123456789u;

static u32 _rng_next(void) {
    u32 x = _rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    _rng_state = x;
    return x;
    }

static i32 _rng_range(i32 min_val, i32 max_val) {
    return min_val + (i32)(_rng_next() % (u32)(max_val - min_val + 1));
    }

static u64 gen_unavail_mask(i32 period_num, i32 pct_chance) {
    u64 mask = 0;
    for (i32 p = 0; p < period_num; p++) {
        if (_rng_range(1, 100) <= pct_chance) {
            mask |= (1ULL << p);
            }
        }
    return mask;
    }

int main(void) {
    // Tune scale here
    i32 target_rooms    = 100;
    i32 target_teachers = 300;
    i32 target_courses  = 1000;
    i32 target_cohorts  = 100;

    i32 period_per_day  = 4;
    i32 day_num         = 6;
    i32 period_num      = period_per_day * day_num;

    UETXL_Desc desc = {
        .room_num       = target_rooms,
        .teacher_num    = target_teachers,
        .course_num     = target_courses,
        .cohort_num     = target_cohorts,
        .period_per_day = period_per_day,
        .day_num        = day_num,
        };
    uetxl_set_desc_with_default_params(&desc);
    desc.solver_max_iter_num = 1000;
    uetxl_init(desc);

    // 1. Generate Rooms (65% Normal, 25% Lab, 10% Field)
    for (i32 r = 0; r < target_rooms; r++) {
        ROOM_TYPE type  = ROOM_TYPE_NORMAL;
        i32 cap         = _rng_range(60, 120);

        i32 roll = (r * 100) / target_rooms;
        if (roll >= 90) {
            type    = ROOM_TYPE_FIELD;
            cap     = _rng_range(100, 150);
            }
        else if (roll >= 65) {
            type    = ROOM_TYPE_LAB;
            cap     = _rng_range(40, 60);
            }

        RoomDef room = {
            .id                         = r + 1,
            .type                       = type,
            .student_cap                = cap,
            .unavailable_period_mask    = gen_unavail_mask(period_num, 10),
            };
        snprintf(room.name, sizeof(room.name), "R-%03d", r + 1);
        uetxl_add_room(room);
        }

    // 2. Generate Teachers
    for (i32 t = 0; t < target_teachers; t++) {
        TeacherDef teacher = {
            .id                         = t + 1,
            .max_period_per_day         = _rng_range(2, 3),
            .unavailable_period_mask    = gen_unavail_mask(period_num, 15),
            };
        snprintf(teacher.name, sizeof(teacher.name), "T-%03d", t + 1);
        uetxl_add_teacher(teacher);
        }

    // 3. Generate Courses (matching room type distribution)
    for (i32 c = 0; c < target_courses; c++) {
        ROOM_TYPE req_room  = ROOM_TYPE_NORMAL;
        i32 students        = _rng_range(40, 80);

        i32 roll = _rng_range(0, 99);
        if (roll >= 90) {
            req_room    = ROOM_TYPE_FIELD;
            students    = _rng_range(80, 120);
            }
        else if (roll >= 65) {
            req_room    = ROOM_TYPE_LAB;
            students    = _rng_range(35, 50);
            }

        CourseDef course = {
            .id                         = c + 1,
            .lecture_idx                = 0,
            .teacher_idx                = _rng_range(0, target_teachers - 1),
            .required_room_mask         = req_room,
            .unavailable_period_mask    = gen_unavail_mask(period_num, 5),
            .flags                      = COURSE_FLAG_NORMAL,
            .student_num                = students,
            };
        snprintf(course.name, sizeof(course.name), "C-%04d", c + 1);
        uetxl_add_course(course);
        }

    // 4. Generate Cohorts (partition courses cleanly across cohorts)
    i32 *tmp_course_list    = malloc((usize)target_courses * sizeof(i32));
    i32 base_per_cohort     = target_courses / target_cohorts;
    i32 remainder           = target_courses % target_cohorts;
    i32 cursor              = 0;

    for (i32 k = 0; k < target_cohorts; k++) {
        i32 count = base_per_cohort + (k < remainder ? 1 : 0);
        if (count == 0) {
            break;
            }

        for (i32 j = 0; j < count; j++) {
            tmp_course_list[j] = cursor++;
            }

        CohortDef cohort = {
            .id             = k + 1,
            .course_num     = count,
            .student_num    = _rng_range(40, 65),
            };
        snprintf(cohort.name, sizeof(cohort.name), "K-%02d", k + 1);

        i32 cohort_idx = uetxl_add_cohort(cohort);
        uetxl_set_cohort_course_list(cohort_idx, tmp_course_list);
        }

    free(tmp_course_list);

    // 5. Solve
    uetxl_solve();
    Timetable timetable = uetxl_get_timetable();

    // 6. Analyze
    TimetableAnalyze analyze = uetxl_analyze_timetable(&timetable);
    printf("\n=== Timetable Analysis ===\n");
    printf("teacher_on_same_period_num:        %d\n", analyze.teacher_on_same_period_num);
    printf("teacher_on_unavailable_num:        %d\n", analyze.teacher_on_unavailable_num);
    printf("teacher_over_max_daily_num:        %d\n", analyze.teacher_over_max_daily_num);
    printf("room_on_same_period_num:           %d\n", analyze.room_on_same_period_num);
    printf("room_on_unavailable_num:           %d\n", analyze.room_on_unavailable_num);
    printf("room_over_capacity_num:            %d\n", analyze.room_over_capacity_num);
    printf("course_at_wrong_room_num:          %d\n", analyze.course_at_wrong_room_num);
    printf("course_on_unavailable_num:         %d\n", analyze.course_on_unavailable_num);
    printf("cohort_courses_on_same_period_num: %d\n", analyze.cohort_courses_on_same_period_num);

    uetxl_destroy();
    return 0;
    }
