// AI GENERATED EXAMPLE
#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main(void) {
    // Init
    UETXL_Desc desc = {
        .teacher_num    = 12,
        .room_num       = 11,
        .course_num     = 15,
        .cohort_num     = 6,
        .slot_per_day   = 4, // 2 morning slots + 2 afternoon slots
        .day_num        = 6, // Mon - Sat (24 total slots)
        };
    uetxl_init(desc);

    // Teacher
    i32 t_an = uetxl_teacher_add((TeacherDef){
        .id                 = 1,
        .name               = "TS. Nguyen Van An",
        .max_slot_per_day   = 2,
        });

    i32 t_binh = uetxl_teacher_add((TeacherDef){
        .id                 = 2,
        .name               = "PGS.TS. Tran Thi Binh",
        .max_slot_per_day   = 2,
        });

    i32 t_cuong = uetxl_teacher_add((TeacherDef){
        .id                 = 3,
        .name               = "ThS. Le Hoang Cuong",
        .max_slot_per_day   = 3,
        });

    i32 t_dung = uetxl_teacher_add((TeacherDef){
        .id                 = 4,
        .name               = "TS. Pham Minh Dung",
        .max_slot_per_day   = 2,
        });

    i32 t_ha = uetxl_teacher_add((TeacherDef){
        .id                 = 5,
        .name               = "ThS. Vu Thu Ha",
        .max_slot_per_day   = 3,
        });

    i32 t_khanh = uetxl_teacher_add((TeacherDef){
        .id                 = 6,
        .name               = "TS. Hoang Quoc Khanh",
        .max_slot_per_day   = 2,
        });

    i32 t_linh = uetxl_teacher_add((TeacherDef){
        .id                 = 7,
        .name               = "ThS. Dang Tuan Linh",
        .max_slot_per_day   = 3,
        });

    i32 t_minh = uetxl_teacher_add((TeacherDef){
        .id                 = 8,
        .name               = "ThS. Bui Duc Minh",
        .max_slot_per_day   = 3,
        });

    i32 t_nam = uetxl_teacher_add((TeacherDef){
        .id                 = 9,
        .name               = "TS. Do Hai Nam",
        .max_slot_per_day   = 2,
        });

    i32 t_oanh = uetxl_teacher_add((TeacherDef){
        .id                 = 10,
        .name               = "ThS. Ngo Kim Oanh",
        .max_slot_per_day   = 3,
        });

    i32 t_phong = uetxl_teacher_add((TeacherDef){
        .id                 = 11,
        .name               = "PGS.TS. Dinh Thanh Phong",
        .max_slot_per_day   = 2,
        });

    i32 t_quyen = uetxl_teacher_add((TeacherDef){
        .id                 = 12,
        .name               = "ThS. Ly Thi Quyen",
        .max_slot_per_day   = 3,
        });

    // Room
    uetxl_room_add((RoomDef){
        .id             = 1,
        .name           = "101-GD2",
        .type           = ROOM_TYPE_NORMAL,
        .student_cap    = 120,
        });

    uetxl_room_add((RoomDef){
        .id             = 2,
        .name           = "205-GD2",
        .type           = ROOM_TYPE_NORMAL,
        .student_cap    = 80,
        });

    uetxl_room_add((RoomDef){
        .id             = 3,
        .name           = "302-GD3",
        .type           = ROOM_TYPE_NORMAL,
        .student_cap    = 70,
        });

    uetxl_room_add((RoomDef){
        .id             = 4,
        .name           = "401-G2",
        .type           = ROOM_TYPE_NORMAL,
        .student_cap    = 60,
        });

    uetxl_room_add((RoomDef){
        .id             = 5,
        .name           = "104-GD3",
        .type           = ROOM_TYPE_NORMAL,
        .student_cap    = 90,
        });

    uetxl_room_add((RoomDef){
        .id             = 6,
        .name           = "PM201-G2",
        .type           = ROOM_TYPE_LAB,
        .student_cap    = 45,
        });

    uetxl_room_add((RoomDef){
        .id             = 7,
        .name           = "PM202-G2",
        .type           = ROOM_TYPE_LAB,
        .student_cap    = 45,
        });

    uetxl_room_add((RoomDef){
        .id             = 8,
        .name           = "PM305-G2",
        .type           = ROOM_TYPE_LAB,
        .student_cap    = 50,
        });

    uetxl_room_add((RoomDef){
        .id             = 9,
        .name           = "PM402-G2",
        .type           = ROOM_TYPE_LAB,
        .student_cap    = 55,
        });

    uetxl_room_add((RoomDef){
        .id             = 10,
        .name           = "SAN-BONG",
        .type           = ROOM_TYPE_FIELD,
        .student_cap    = 150,
        });

    uetxl_room_add((RoomDef){
        .id             = 11,
        .name           = "NHA-THI-DAU",
        .type           = ROOM_TYPE_FIELD,
        .student_cap    = 100,
        });

    // Course
    i32 c_int1008 = uetxl_course_add((CourseDef){
        .id                 = 1008,
        .name               = "INT1008",
        .teacher_idx        = t_cuong,
        .required_room_type = ROOM_TYPE_LAB,
        .flags              = COURSE_FLAG_HIGHFAIL,
        .lecture_num        = 1,
        .student_num        = 45,
        });

    i32 c_int2204 = uetxl_course_add((CourseDef){
        .id                 = 2204,
        .name               = "INT2204",
        .teacher_idx        = t_ha,
        .required_room_type = ROOM_TYPE_LAB,
        .flags              = COURSE_FLAG_NORMAL,
        .lecture_num        = 1,
        .student_num        = 45,
        });

    i32 c_int2210 = uetxl_course_add((CourseDef){
        .id                 = 2210,
        .name               = "INT2210",
        .teacher_idx        = t_an,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT,
        .lecture_num        = 1,
        .student_num        = 60,
        });

    i32 c_int2211 = uetxl_course_add((CourseDef){
        .id                 = 2211,
        .name               = "INT2211",
        .teacher_idx        = t_binh,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_IMPORTANT,
        .lecture_num        = 1,
        .student_num        = 60,
        });

    i32 c_int2212 = uetxl_course_add((CourseDef){
        .id                 = 2212,
        .name               = "INT2212",
        .teacher_idx        = t_dung,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_NORMAL,
        .lecture_num        = 1,
        .student_num        = 60,
        });

    i32 c_int2213 = uetxl_course_add((CourseDef){
        .id                 = 2213,
        .name               = "INT2213",
        .teacher_idx        = t_linh,
        .required_room_type = ROOM_TYPE_LAB,
        .flags              = COURSE_FLAG_NORMAL,
        .lecture_num        = 1,
        .student_num        = 45,
        });

    i32 c_int2214 = uetxl_course_add((CourseDef){
        .id                 = 2214,
        .name               = "INT2214",
        .teacher_idx        = t_khanh,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_HIGHFAIL,
        .lecture_num        = 1,
        .student_num        = 60,
        });

    i32 c_int3306 = uetxl_course_add((CourseDef){
        .id                 = 3306,
        .name               = "INT3306",
        .teacher_idx        = t_ha,
        .required_room_type = ROOM_TYPE_LAB,
        .flags              = COURSE_FLAG_ELECTIVE,
        .lecture_num        = 1,
        .student_num        = 45,
        });

    i32 c_int3401 = uetxl_course_add((CourseDef){
        .id                 = 3401,
        .name               = "INT3401",
        .teacher_idx        = t_binh,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_ELECTIVE,
        .lecture_num        = 1,
        .student_num        = 60,
        });

    i32 c_int3111 = uetxl_course_add((CourseDef){
        .id                 = 3111,
        .name               = "INT3111",
        .teacher_idx        = t_nam,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_IMPORTANT,
        .lecture_num        = 2,
        .student_num        = 75,
        });

    i32 c_int3202 = uetxl_course_add((CourseDef){
        .id                 = 3202,
        .name               = "INT3202",
        .teacher_idx        = t_oanh,
        .required_room_type = ROOM_TYPE_LAB,
        .flags              = COURSE_FLAG_NORMAL,
        .lecture_num        = 1,
        .student_num        = 50,
        });

    i32 c_int3505 = uetxl_course_add((CourseDef){
        .id                 = 3505,
        .name               = "INT3505",
        .teacher_idx        = t_phong,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT,
        .lecture_num        = 2,
        .student_num        = 80,
        });

    i32 c_mat1093 = uetxl_course_add((CourseDef){
        .id                 = 1093,
        .name               = "MAT1093",
        .teacher_idx        = t_quyen,
        .required_room_type = ROOM_TYPE_NORMAL,
        .flags              = COURSE_FLAG_HIGHFAIL,
        .lecture_num        = 2,
        .student_num        = 90,
        });

    i32 c_pes1015 = uetxl_course_add((CourseDef){
        .id                 = 1015,
        .name               = "PES1015",
        .teacher_idx        = t_minh,
        .required_room_type = ROOM_TYPE_FIELD,
        .flags              = COURSE_FLAG_NORMAL,
        .lecture_num        = 1,
        .student_num        = 120,
        });

    i32 c_pes1020 = uetxl_course_add((CourseDef){
        .id                 = 1020,
        .name               = "PES1020",
        .teacher_idx        = t_minh,
        .required_room_type = ROOM_TYPE_FIELD,
        .flags              = COURSE_FLAG_ELECTIVE,
        .lecture_num        = 1,
        .student_num        = 95,
        });

    // Cohort
    i32 cn1 = uetxl_cohort_add((CohortDef){
        .id             = 1,
        .name           = "K68-CN1",
        .course_num     = 5,
        .student_num    = 55,
        });
    uetxl_cohort_set_course_list(cn1, (i32[]){ c_int2210, c_int2211, c_int2212, c_int2214, c_pes1015 });

    i32 cn2 = uetxl_cohort_add((CohortDef){
        .id             = 2,
        .name           = "K68-CN2",
        .course_num     = 5,
        .student_num    = 40,
        });
    uetxl_cohort_set_course_list(cn2, (i32[]){ c_int2204, c_int2211, c_int2213, c_int3306, c_pes1015 });

    i32 cn5 = uetxl_cohort_add((CohortDef){
        .id             = 5,
        .name           = "K68-CN5",
        .course_num     = 5,
        .student_num    = 65,
        });
    uetxl_cohort_set_course_list(cn5, (i32[]){ c_int3111, c_int3202, c_int3505, c_mat1093, c_pes1020 });

    i32 cn8 = uetxl_cohort_add((CohortDef){
        .id             = 8,
        .name           = "K68-CN8",
        .course_num     = 5,
        .student_num    = 42,
        });
    uetxl_cohort_set_course_list(cn8, (i32[]){ c_int2210, c_int2213, c_int2214, c_int3306, c_int3401 });

    i32 cn10 = uetxl_cohort_add((CohortDef){
        .id             = 10,
        .name           = "K68-CN10",
        .course_num     = 6,
        .student_num    = 48,
        });
    uetxl_cohort_set_course_list(cn10, (i32[]){ c_int1008, c_int2204, c_int3111, c_int3202, c_mat1093, c_pes1020 });

    i32 cn12 = uetxl_cohort_add((CohortDef){
        .id             = 12,
        .name           = "K68-CN12",
        .course_num     = 4,
        .student_num    = 40,
        });
    uetxl_cohort_set_course_list(cn12, (i32[]){ c_int1008, c_int2210, c_int3401, c_pes1015 });

    // Print Input
    const char *day_names[7] = { "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun" };

    printf("Loaded %d teachers, %d rooms, %d courses, %d cohorts.\n",
           desc.teacher_num, desc.room_num, desc.course_num, desc.cohort_num);

    for (i32 i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("[%s] (%d students, %d courses): ", cohort.name, cohort.student_num, cohort.course_num);
        for (i32 j = 0; j < cohort.course_num; ++j) {
            CourseDef course    = uetxl_course_get(cohort.course_idx_list[j]);
            TeacherDef teacher  = uetxl_teacher_get(course.teacher_idx);
            printf("%s(%s) ", course.name, teacher.name);
            }
        printf("\n");
        }

    // Solve
    uetxl_solve();
    Timetable timetable = uetxl_get_timetable();

    // Print Master Timetable
    printf("\n=== MASTER TIMETABLE (%d entries) ===\n", timetable.len);
    printf("%-5s %-5s | %-10s | %-12s | %-25s\n", "Day", "Slot", "Course", "Room", "Teacher");
    printf("--------------------------------------------------------------------\n");
    for (i32 i = 0; i < timetable.len; ++i) {
        TimetableEntry entry    = timetable.list[i];
        CourseDef course        = uetxl_course_get(entry.course_idx);
        RoomDef room            = uetxl_room_get(entry.room_idx);
        TeacherDef teacher      = uetxl_teacher_get(course.teacher_idx);

        i32 day     = uetxl_get_slot_day(entry.slot_idx);
        i32 slot    = uetxl_get_slot_idx_in_day(entry.slot_idx);

        printf("%-5s %-5d | %-10s | %-12s | %-25s\n",
               day_names[day], slot + 1, course.name, room.name, teacher.name);
        }

    // Print Timetable per Cohort
    printf("\n=== COHORT TIMETABLES ===\n");
    for (i32 i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("\n[%s] (%d students):\n", cohort.name, cohort.student_num);

        for (i32 j = 0; j < cohort.course_num; ++j) {
            i32 target_course_idx = cohort.course_idx_list[j];
            for (i32 k = 0; k < timetable.len; ++k) {
                TimetableEntry entry = timetable.list[k];
                if (entry.course_idx == target_course_idx) {
                    CourseDef course    = uetxl_course_get(entry.course_idx);
                    RoomDef room        = uetxl_room_get(entry.room_idx);
                    TeacherDef teacher  = uetxl_teacher_get(course.teacher_idx);

                    i32 day     = uetxl_get_slot_day(entry.slot_idx);
                    i32 slot    = uetxl_get_slot_idx_in_day(entry.slot_idx);

                    printf("  - %-3s Slot %d | %-8s | Room: %-11s | %s\n",
                           day_names[day], slot + 1, course.name, room.name, teacher.name);
                    }
                }
            }
        }

    uetxl_destroy();
    return 0;
    }
