#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main(void) {
    UETXL_Desc desc = {
        .teacher_num  = 8,
        .room_num     = 8,
        .course_num   = 10,
        .cohort_num   = 4,
        .slot_per_day = 4, // 2 morning slots + 2 afternoon slots
        .day_num      = 6, // Mon - Sat (24 total slots)
    };
    uetxl_init(desc);

    // Teacher
    TeacherDefIdx t_an    = teacher_def_add((TeacherDef){ .id = 1, .max_slot_per_day = 2, .name = "TS. Nguyen Van An" });
    TeacherDefIdx t_binh  = teacher_def_add((TeacherDef){ .id = 2, .max_slot_per_day = 2, .name = "PGS.TS. Tran Thi Binh" });
    TeacherDefIdx t_cuong = teacher_def_add((TeacherDef){ .id = 3, .max_slot_per_day = 3, .name = "ThS. Le Hoang Cuong" });
    TeacherDefIdx t_dung  = teacher_def_add((TeacherDef){ .id = 4, .max_slot_per_day = 2, .name = "TS. Pham Minh Dung" });
    TeacherDefIdx t_ha    = teacher_def_add((TeacherDef){ .id = 5, .max_slot_per_day = 3, .name = "ThS. Vu Thu Ha" });
    TeacherDefIdx t_khanh = teacher_def_add((TeacherDef){ .id = 6, .max_slot_per_day = 2, .name = "TS. Hoang Quoc Khanh" });
    TeacherDefIdx t_linh  = teacher_def_add((TeacherDef){ .id = 7, .max_slot_per_day = 3, .name = "ThS. Dang Tuan Linh" });
    TeacherDefIdx t_minh  = teacher_def_add((TeacherDef){ .id = 8, .max_slot_per_day = 3, .name = "ThS. Bui Duc Minh" });

    // Room
    room_def_add((RoomDef){ .id = 1, .type = ROOM_TYPE_NORMAL, .student_cap = 120, .name = "101-GD2" });
    room_def_add((RoomDef){ .id = 2, .type = ROOM_TYPE_NORMAL, .student_cap = 80,  .name = "205-GD2" });
    room_def_add((RoomDef){ .id = 3, .type = ROOM_TYPE_NORMAL, .student_cap = 70,  .name = "302-GD3" });
    room_def_add((RoomDef){ .id = 4, .type = ROOM_TYPE_NORMAL, .student_cap = 60,  .name = "401-G2" });
    room_def_add((RoomDef){ .id = 5, .type = ROOM_TYPE_LAB,    .student_cap = 45,  .name = "PM201-G2" });
    room_def_add((RoomDef){ .id = 6, .type = ROOM_TYPE_LAB,    .student_cap = 45,  .name = "PM202-G2" });
    room_def_add((RoomDef){ .id = 7, .type = ROOM_TYPE_LAB,    .student_cap = 50,  .name = "PM305-G2" });
    room_def_add((RoomDef){ .id = 8, .type = ROOM_TYPE_FIELD,  .student_cap = 150, .name = "SAN-BONG" });

    // Course
    CourseDefIdx c_int1008 = course_def_add((CourseDef){
        .id = 1008, .teacher_idx = t_cuong, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_HIGHFAIL, .lecture_num = 1, .student_num = 45, .name = "INT1008"
    });
    CourseDefIdx c_int2204 = course_def_add((CourseDef){
        .id = 2204, .teacher_idx = t_ha, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 45, .name = "INT2204"
    });
    CourseDefIdx c_int2210 = course_def_add((CourseDef){
        .id = 2210, .teacher_idx = t_an, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT, .lecture_num = 1, .student_num = 60, .name = "INT2210"
    });
    CourseDefIdx c_int2211 = course_def_add((CourseDef){
        .id = 2211, .teacher_idx = t_binh, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_IMPORTANT, .lecture_num = 1, .student_num = 60, .name = "INT2211"
    });
    CourseDefIdx c_int2212 = course_def_add((CourseDef){
        .id = 2212, .teacher_idx = t_dung, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 60, .name = "INT2212"
    });
    CourseDefIdx c_int2213 = course_def_add((CourseDef){
        .id = 2213, .teacher_idx = t_linh, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 45, .name = "INT2213"
    });
    CourseDefIdx c_int2214 = course_def_add((CourseDef){
        .id = 2214, .teacher_idx = t_khanh, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_HIGHFAIL, .lecture_num = 1, .student_num = 60, .name = "INT2214"
    });
    CourseDefIdx c_int3306 = course_def_add((CourseDef){
        .id = 3306, .teacher_idx = t_ha, .required_room_type = ROOM_TYPE_LAB,
        .flags = COURSE_FLAG_ELECTIVE, .lecture_num = 1, .student_num = 45, .name = "INT3306"
    });
    CourseDefIdx c_int3401 = course_def_add((CourseDef){
        .id = 3401, .teacher_idx = t_binh, .required_room_type = ROOM_TYPE_NORMAL,
        .flags = COURSE_FLAG_ELECTIVE, .lecture_num = 1, .student_num = 60, .name = "INT3401"
    });
    CourseDefIdx c_pes1015 = course_def_add((CourseDef){
        .id = 1015, .teacher_idx = t_minh, .required_room_type = ROOM_TYPE_FIELD,
        .flags = COURSE_FLAG_NORMAL, .lecture_num = 1, .student_num = 120, .name = "PES1015"
    });

    // Cohort
    CohortDefIdx cn1 = cohort_def_add((CohortDef){ .id = 1, .course_num = 5, .student_num = 55, .name = "K68-CN1" });
    CourseDefIdx cn1_courses[] = { c_int2210, c_int2211, c_int2212, c_int2214, c_pes1015 };
    cohort_def_set_course_list(cn1, cn1_courses);

    CohortDefIdx cn2 = cohort_def_add((CohortDef){ .id = 2, .course_num = 5, .student_num = 40, .name = "K68-CN2" });
    CourseDefIdx cn2_courses[] = { c_int2204, c_int2211, c_int2213, c_int3306, c_pes1015 };
    cohort_def_set_course_list(cn2, cn2_courses);

    CohortDefIdx cn8 = cohort_def_add((CohortDef){ .id = 8, .course_num = 5, .student_num = 42, .name = "K68-CN8" });
    CourseDefIdx cn8_courses[] = { c_int2210, c_int2213, c_int2214, c_int3306, c_int3401 };
    cohort_def_set_course_list(cn8, cn8_courses);

    CohortDefIdx cn12 = cohort_def_add((CohortDef){ .id = 12, .course_num = 4, .student_num = 40, .name = "K68-CN12" });
    CourseDefIdx cn12_courses[] = { c_int1008, c_int2210, c_int3401, c_pes1015 };
    cohort_def_set_course_list(cn12, cn12_courses);

    // Print
    printf("Loaded %d teachers, %d rooms, %d courses, %d cohorts.\n",
           teacher_def_list.len, room_def_list.len, course_def_list.len, cohort_def_list.len);

    for (i32 i = 0; i < cohort_def_list.len; ++i) {
        CohortDef cohort = cohort_def_list.buf[i];
        printf("[%s] (%d students, %d courses): ", cohort.name, cohort.student_num, cohort.course_num);
        for (i32 j = 0; j < cohort.course_num; ++j) {
            CourseDef course = course_def_list.buf[cohort.course_list[j]];
            TeacherDef teacher = teacher_def_list.buf[course.teacher_idx];
            printf("%s(%s) ", course.name, teacher.name);
        }
        printf("\n");
    }

    return 0;
}
