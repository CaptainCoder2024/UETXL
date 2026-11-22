// AI GENERATED EXAMPLE
#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main(void) {
    UETXL_Desc desc = {
        .teacher_num  = 12,
        .room_num     = 11,
        .course_num   = 15,
        .cohort_num   = 6,
        .slot_per_day = 4, // 2 morning slots + 2 afternoon slots
        .day_num      = 6, // Mon - Sat (24 total slots)
    };
    uetxl_init(desc);

    // Teacher
    TeacherDefIdx t_an     = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 2, .id = 1,  .name = "TS. Nguyen Van An" });
    TeacherDefIdx t_binh   = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 2, .id = 2,  .name = "PGS.TS. Tran Thi Binh" });
    TeacherDefIdx t_cuong  = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 3, .id = 3,  .name = "ThS. Le Hoang Cuong" });
    TeacherDefIdx t_dung   = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 2, .id = 4,  .name = "TS. Pham Minh Dung" });
    TeacherDefIdx t_ha     = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 3, .id = 5,  .name = "ThS. Vu Thu Ha" });
    TeacherDefIdx t_khanh  = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 2, .id = 6,  .name = "TS. Hoang Quoc Khanh" });
    TeacherDefIdx t_linh   = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 3, .id = 7,  .name = "ThS. Dang Tuan Linh" });
    TeacherDefIdx t_minh   = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 3, .id = 8,  .name = "ThS. Bui Duc Minh" });
    TeacherDefIdx t_nam    = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 2, .id = 9,  .name = "TS. Do Hai Nam" });
    TeacherDefIdx t_oanh   = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 3, .id = 10, .name = "ThS. Ngo Kim Oanh" });
    TeacherDefIdx t_phong  = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 2, .id = 11, .name = "PGS.TS. Dinh Thanh Phong" });
    TeacherDefIdx t_quyen  = uetxl_teacher_add((TeacherDef){ .max_slot_per_day = 3, .id = 12, .name = "ThS. Ly Thi Quyen" });

    // Room
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_NORMAL, .student_cap = 120, .id = 1,  .name = "101-GD2" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_NORMAL, .student_cap = 80,  .id = 2,  .name = "205-GD2" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_NORMAL, .student_cap = 70,  .id = 3,  .name = "302-GD3" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_NORMAL, .student_cap = 60,  .id = 4,  .name = "401-G2" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_NORMAL, .student_cap = 90,  .id = 5,  .name = "104-GD3" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_LAB,    .student_cap = 45,  .id = 6,  .name = "PM201-G2" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_LAB,    .student_cap = 45,  .id = 7,  .name = "PM202-G2" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_LAB,    .student_cap = 50,  .id = 8,  .name = "PM305-G2" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_LAB,    .student_cap = 55,  .id = 9,  .name = "PM402-G2" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_FIELD,  .student_cap = 150, .id = 10, .name = "SAN-BONG" });
    uetxl_room_add((RoomDef){ .type = ROOM_TYPE_FIELD,  .student_cap = 100, .id = 11, .name = "NHA-THI-DAU" });

    // Course
    CourseDefIdx c_int1008 = uetxl_course_add((CourseDef){
        .teacher_idx = t_cuong, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_HIGHFAIL, .lecture_num = 1, .student_num = 45, .id = 1008, .name = "INT1008"
    });
    CourseDefIdx c_int2204 = uetxl_course_add((CourseDef){
        .teacher_idx = t_ha, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 45, .id = 2204, .name = "INT2204"
    });
    CourseDefIdx c_int2210 = uetxl_course_add((CourseDef){
        .teacher_idx = t_an, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT, .lecture_num = 1, .student_num = 60, .id = 2210, .name = "INT2210"
    });
    CourseDefIdx c_int2211 = uetxl_course_add((CourseDef){
        .teacher_idx = t_binh, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_IMPORTANT, .lecture_num = 1, .student_num = 60, .id = 2211, .name = "INT2211"
    });
    CourseDefIdx c_int2212 = uetxl_course_add((CourseDef){
        .teacher_idx = t_dung, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 60, .id = 2212, .name = "INT2212"
    });
    CourseDefIdx c_int2213 = uetxl_course_add((CourseDef){
        .teacher_idx = t_linh, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 45, .id = 2213, .name = "INT2213"
    });
    CourseDefIdx c_int2214 = uetxl_course_add((CourseDef){
        .teacher_idx = t_khanh, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_HIGHFAIL, .lecture_num = 1, .student_num = 60, .id = 2214, .name = "INT2214"
    });
    CourseDefIdx c_int3306 = uetxl_course_add((CourseDef){
        .teacher_idx = t_ha, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_ELECTIVE, .lecture_num = 1, .student_num = 45, .id = 3306, .name = "INT3306"
    });
    CourseDefIdx c_int3401 = uetxl_course_add((CourseDef){
        .teacher_idx = t_binh, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_ELECTIVE, .lecture_num = 1, .student_num = 60, .id = 3401, .name = "INT3401"
    });
    CourseDefIdx c_int3111 = uetxl_course_add((CourseDef){
        .teacher_idx = t_nam, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_IMPORTANT, .lecture_num = 2, .student_num = 75, .id = 3111, .name = "INT3111"
    });
    CourseDefIdx c_int3202 = uetxl_course_add((CourseDef){
        .teacher_idx = t_oanh, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 50, .id = 3202, .name = "INT3202"
    });
    CourseDefIdx c_int3505 = uetxl_course_add((CourseDef){
        .teacher_idx = t_phong, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT, .lecture_num = 2, .student_num = 80, .id = 3505, .name = "INT3505"
    });
    CourseDefIdx c_mat1093 = uetxl_course_add((CourseDef){
        .teacher_idx = t_quyen, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_HIGHFAIL, .lecture_num = 2, .student_num = 90, .id = 1093, .name = "MAT1093"
    });
    CourseDefIdx c_pes1015 = uetxl_course_add((CourseDef){
        .teacher_idx = t_minh, .required_room_type = ROOM_TYPE_FIELD,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 120, .id = 1015, .name = "PES1015"
    });
    CourseDefIdx c_pes1020 = uetxl_course_add((CourseDef){
        .teacher_idx = t_minh, .required_room_type = ROOM_TYPE_FIELD,
        .flags = COURSE_FLAG_ELECTIVE, .lecture_num = 1, .student_num = 95, .id = 1020, .name = "PES1020"
    });

    // Cohort
    CohortDefIdx cn1 = uetxl_cohort_add((CohortDef){ .course_num = 5, .student_num = 55, .id = 1, .name = "K68-CN1" });
    CourseDefIdx cn1_courses[] = { c_int2210, c_int2211, c_int2212, c_int2214, c_pes1015 };
    uetxl_cohort_set_course_list(cn1, cn1_courses);

    CohortDefIdx cn2 = uetxl_cohort_add((CohortDef){ .course_num = 5, .student_num = 40, .id = 2, .name = "K68-CN2" });
    CourseDefIdx cn2_courses[] = { c_int2204, c_int2211, c_int2213, c_int3306, c_pes1015 };
    uetxl_cohort_set_course_list(cn2, cn2_courses);

    CohortDefIdx cn5 = uetxl_cohort_add((CohortDef){ .course_num = 5, .student_num = 65, .id = 5, .name = "K68-CN5" });
    CourseDefIdx cn5_courses[] = { c_int3111, c_int3202, c_int3505, c_mat1093, c_pes1020 };
    uetxl_cohort_set_course_list(cn5, cn5_courses);

    CohortDefIdx cn8 = uetxl_cohort_add((CohortDef){ .course_num = 5, .student_num = 42, .id = 8, .name = "K68-CN8" });
    CourseDefIdx cn8_courses[] = { c_int2210, c_int2213, c_int2214, c_int3306, c_int3401 };
    uetxl_cohort_set_course_list(cn8, cn8_courses);

    CohortDefIdx cn10 = uetxl_cohort_add((CohortDef){ .course_num = 6, .student_num = 48, .id = 10, .name = "K68-CN10" });
    CourseDefIdx cn10_courses[] = { c_int1008, c_int2204, c_int3111, c_int3202, c_mat1093, c_pes1020 };
    uetxl_cohort_set_course_list(cn10, cn10_courses);

    CohortDefIdx cn12 = uetxl_cohort_add((CohortDef){ .course_num = 4, .student_num = 40, .id = 12, .name = "K68-CN12" });
    CourseDefIdx cn12_courses[] = { c_int1008, c_int2210, c_int3401, c_pes1015 };
    uetxl_cohort_set_course_list(cn12, cn12_courses);

    // Print Input
    printf("Loaded %d teachers, %d rooms, %d courses, %d cohorts.\n",
           desc.teacher_num, desc.room_num, desc.course_num, desc.cohort_num);

    for (CohortDefIdx i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("[%s] (%d students, %d courses): ", cohort.name, cohort.student_num, cohort.course_num);
        for (i32 j = 0; j < cohort.course_num; ++j) {
            CourseDef course = uetxl_course_get(cohort.course_list[j]);
            TeacherDef teacher = uetxl_teacher_get(course.teacher_idx);
            printf("%s(%s) ", course.name, teacher.name);
        }
        printf("\n");
    }

    // Solve
    uetxl_solve();
    Timetable timetable = uetxl_get_timetable();

    const char *day_names[] = { "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun" };

    // Print Master Timetable
    printf("\n=== MASTER TIMETABLE (%d entries) ===\n", timetable.len);
    printf("%-5s %-5s | %-10s | %-12s | %-25s\n", "Day", "Slot", "Course", "Room", "Teacher");
    printf("--------------------------------------------------------------------\n");
    for (i32 i = 0; i < timetable.len; ++i) {
        TimetableEntry entry = timetable.list[i];
        CourseDef course     = uetxl_course_get(entry.course_idx);
        RoomDef room         = uetxl_room_get(entry.room_idx);
        TeacherDef teacher   = uetxl_teacher_get(course.teacher_idx);

        i32 day  = uetxl_get_slot_day(entry.slot_idx);
        i32 slot = uetxl_get_slot_idx_in_day(entry.slot_idx);

        printf("%-5s %-5d | %-10s | %-12s | %-25s\n",
               day_names[day], slot + 1, course.name, room.name, teacher.name);
    }

    // Print Timetable per Cohort
    printf("\n=== COHORT TIMETABLES ===\n");
    for (CohortDefIdx i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("\n[%s] (%d students):\n", cohort.name, cohort.student_num);

        for (i32 j = 0; j < cohort.course_num; ++j) {
            CourseDefIdx target_course_idx = cohort.course_list[j];
            for (i32 k = 0; k < timetable.len; ++k) {
                TimetableEntry entry = timetable.list[k];
                if (entry.course_idx == target_course_idx) {
                    CourseDef course   = uetxl_course_get(entry.course_idx);
                    RoomDef room       = uetxl_room_get(entry.room_idx);
                    TeacherDef teacher = uetxl_teacher_get(course.teacher_idx);

                    i32 day  = uetxl_get_slot_day(entry.slot_idx);
                    i32 slot = uetxl_get_slot_idx_in_day(entry.slot_idx);

                    printf("  - %-3s Slot %d | %-8s | Room: %-11s | %s\n",
                           day_names[day], slot + 1, course.name, room.name, teacher.name);
                }
            }
        }
    }

    uetxl_destroy();
    return 0;
}
