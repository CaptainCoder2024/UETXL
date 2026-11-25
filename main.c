/* AI GENERATED EXAMPLE */
#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main(void) {
    UETXL_Desc desc;
    TeacherDef teacher_tmp;
    RoomDef room_tmp;
    CourseDef course_tmp;
    CohortDef cohort_tmp;
    Timetable timetable;

    int t_an, t_binh, t_cuong, t_dung, t_ha, t_khanh;
    int t_linh, t_minh, t_nam, t_oanh, t_phong, t_quyen;

    int c_int1008, c_int2204, c_int2210, c_int2211, c_int2212;
    int c_int2213, c_int2214, c_int3306, c_int3401, c_int3111;
    int c_int3202, c_int3505, c_mat1093, c_pes1015, c_pes1020;

    int cn1, cn2, cn5, cn8, cn10, cn12;
    int cn1_courses[5];
    int cn2_courses[5];
    int cn5_courses[5];
    int cn8_courses[5];
    int cn10_courses[6];
    int cn12_courses[4];

    int i, j, k;
    const char *day_names[7] = { "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun" };

    /* Init */
    memset(&desc, 0, sizeof(desc));
    desc.teacher_num    = 12;
    desc.room_num       = 11;
    desc.course_num     = 15;
    desc.cohort_num     = 6;
    desc.slot_per_day   = 4; /* 2 morning slots + 2 afternoon slots */
    desc.day_num        = 6; /* Mon - Sat (24 total slots) */
    uetxl_init(desc);

    /* Teacher */
    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 1;
    strcpy(teacher_tmp.name, "TS. Nguyen Van An");
    teacher_tmp.max_slot_per_day    = 2;
    t_an = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 2;
    strcpy(teacher_tmp.name, "PGS.TS. Tran Thi Binh");
    teacher_tmp.max_slot_per_day    = 2;
    t_binh = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 3;
    strcpy(teacher_tmp.name, "ThS. Le Hoang Cuong");
    teacher_tmp.max_slot_per_day    = 3;
    t_cuong = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 4;
    strcpy(teacher_tmp.name, "TS. Pham Minh Dung");
    teacher_tmp.max_slot_per_day    = 2;
    t_dung = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 5;
    strcpy(teacher_tmp.name, "ThS. Vu Thu Ha");
    teacher_tmp.max_slot_per_day    = 3;
    t_ha = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 6;
    strcpy(teacher_tmp.name, "TS. Hoang Quoc Khanh");
    teacher_tmp.max_slot_per_day    = 2;
    t_khanh = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 7;
    strcpy(teacher_tmp.name, "ThS. Dang Tuan Linh");
    teacher_tmp.max_slot_per_day    = 3;
    t_linh = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 8;
    strcpy(teacher_tmp.name, "ThS. Bui Duc Minh");
    teacher_tmp.max_slot_per_day    = 3;
    t_minh = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 9;
    strcpy(teacher_tmp.name, "TS. Do Hai Nam");
    teacher_tmp.max_slot_per_day    = 2;
    t_nam = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 10;
    strcpy(teacher_tmp.name, "ThS. Ngo Kim Oanh");
    teacher_tmp.max_slot_per_day    = 3;
    t_oanh = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 11;
    strcpy(teacher_tmp.name, "PGS.TS. Dinh Thanh Phong");
    teacher_tmp.max_slot_per_day    = 2;
    t_phong = uetxl_teacher_add(teacher_tmp);

    memset(&teacher_tmp, 0, sizeof(teacher_tmp));
    teacher_tmp.id                  = 12;
    strcpy(teacher_tmp.name, "ThS. Ly Thi Quyen");
    teacher_tmp.max_slot_per_day    = 3;
    t_quyen = uetxl_teacher_add(teacher_tmp);

    /* Room */
    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 1;
    strcpy(room_tmp.name, "101-GD2");
    room_tmp.type           = ROOM_TYPE_NORMAL;
    room_tmp.student_cap    = 120;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 2;
    strcpy(room_tmp.name, "205-GD2");
    room_tmp.type           = ROOM_TYPE_NORMAL;
    room_tmp.student_cap    = 80;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 3;
    strcpy(room_tmp.name, "302-GD3");
    room_tmp.type           = ROOM_TYPE_NORMAL;
    room_tmp.student_cap    = 70;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 4;
    strcpy(room_tmp.name, "401-G2");
    room_tmp.type           = ROOM_TYPE_NORMAL;
    room_tmp.student_cap    = 60;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 5;
    strcpy(room_tmp.name, "104-GD3");
    room_tmp.type           = ROOM_TYPE_NORMAL;
    room_tmp.student_cap    = 90;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 6;
    strcpy(room_tmp.name, "PM201-G2");
    room_tmp.type           = ROOM_TYPE_LAB;
    room_tmp.student_cap    = 45;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 7;
    strcpy(room_tmp.name, "PM202-G2");
    room_tmp.type           = ROOM_TYPE_LAB;
    room_tmp.student_cap    = 45;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 8;
    strcpy(room_tmp.name, "PM305-G2");
    room_tmp.type           = ROOM_TYPE_LAB;
    room_tmp.student_cap    = 50;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 9;
    strcpy(room_tmp.name, "PM402-G2");
    room_tmp.type           = ROOM_TYPE_LAB;
    room_tmp.student_cap    = 55;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 10;
    strcpy(room_tmp.name, "SAN-BONG");
    room_tmp.type           = ROOM_TYPE_FIELD;
    room_tmp.student_cap    = 150;
    uetxl_room_add(room_tmp);

    memset(&room_tmp, 0, sizeof(room_tmp));
    room_tmp.id             = 11;
    strcpy(room_tmp.name, "NHA-THI-DAU");
    room_tmp.type           = ROOM_TYPE_FIELD;
    room_tmp.student_cap    = 100;
    uetxl_room_add(room_tmp);

    /* Course */
    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 1008;
    strcpy(course_tmp.name, "INT1008");
    course_tmp.teacher_idx          = t_cuong;
    course_tmp.required_room_type   = ROOM_TYPE_LAB;
    course_tmp.flags                = COURSE_FLAG_HIGHFAIL;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 45;
    c_int1008 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 2204;
    strcpy(course_tmp.name, "INT2204");
    course_tmp.teacher_idx          = t_ha;
    course_tmp.required_room_type   = ROOM_TYPE_LAB;
    course_tmp.flags                = COURSE_FLAG_NORMAL;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 45;
    c_int2204 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 2210;
    strcpy(course_tmp.name, "INT2210");
    course_tmp.teacher_idx          = t_an;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 60;
    c_int2210 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 2211;
    strcpy(course_tmp.name, "INT2211");
    course_tmp.teacher_idx          = t_binh;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_IMPORTANT;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 60;
    c_int2211 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 2212;
    strcpy(course_tmp.name, "INT2212");
    course_tmp.teacher_idx          = t_dung;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_NORMAL;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 60;
    c_int2212 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 2213;
    strcpy(course_tmp.name, "INT2213");
    course_tmp.teacher_idx          = t_linh;
    course_tmp.required_room_type   = ROOM_TYPE_LAB;
    course_tmp.flags                = COURSE_FLAG_NORMAL;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 45;
    c_int2213 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 2214;
    strcpy(course_tmp.name, "INT2214");
    course_tmp.teacher_idx          = t_khanh;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_HIGHFAIL;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 60;
    c_int2214 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 3306;
    strcpy(course_tmp.name, "INT3306");
    course_tmp.teacher_idx          = t_ha;
    course_tmp.required_room_type   = ROOM_TYPE_LAB;
    course_tmp.flags                = COURSE_FLAG_ELECTIVE;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 45;
    c_int3306 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 3401;
    strcpy(course_tmp.name, "INT3401");
    course_tmp.teacher_idx          = t_binh;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_ELECTIVE;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 60;
    c_int3401 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 3111;
    strcpy(course_tmp.name, "INT3111");
    course_tmp.teacher_idx          = t_nam;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_IMPORTANT;
    course_tmp.lecture_num          = 2;
    course_tmp.student_num          = 75;
    c_int3111 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 3202;
    strcpy(course_tmp.name, "INT3202");
    course_tmp.teacher_idx          = t_oanh;
    course_tmp.required_room_type   = ROOM_TYPE_LAB;
    course_tmp.flags                = COURSE_FLAG_NORMAL;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 50;
    c_int3202 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 3505;
    strcpy(course_tmp.name, "INT3505");
    course_tmp.teacher_idx          = t_phong;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT;
    course_tmp.lecture_num          = 2;
    course_tmp.student_num          = 80;
    c_int3505 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 1093;
    strcpy(course_tmp.name, "MAT1093");
    course_tmp.teacher_idx          = t_quyen;
    course_tmp.required_room_type   = ROOM_TYPE_NORMAL;
    course_tmp.flags                = COURSE_FLAG_HIGHFAIL;
    course_tmp.lecture_num          = 2;
    course_tmp.student_num          = 90;
    c_mat1093 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 1015;
    strcpy(course_tmp.name, "PES1015");
    course_tmp.teacher_idx          = t_minh;
    course_tmp.required_room_type   = ROOM_TYPE_FIELD;
    course_tmp.flags                = COURSE_FLAG_NORMAL;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 120;
    c_pes1015 = uetxl_course_add(course_tmp);

    memset(&course_tmp, 0, sizeof(course_tmp));
    course_tmp.id                   = 1020;
    strcpy(course_tmp.name, "PES1020");
    course_tmp.teacher_idx          = t_minh;
    course_tmp.required_room_type   = ROOM_TYPE_FIELD;
    course_tmp.flags                = COURSE_FLAG_ELECTIVE;
    course_tmp.lecture_num          = 1;
    course_tmp.student_num          = 95;
    c_pes1020 = uetxl_course_add(course_tmp);

    /* Cohort */
    memset(&cohort_tmp, 0, sizeof(cohort_tmp));
    cohort_tmp.id           = 1;
    strcpy(cohort_tmp.name, "K68-CN1");
    cohort_tmp.course_num   = 5;
    cohort_tmp.student_num  = 55;
    cn1 = uetxl_cohort_add(cohort_tmp);
    cn1_courses[0] = c_int2210; cn1_courses[1] = c_int2211; cn1_courses[2] = c_int2212;
    cn1_courses[3] = c_int2214; cn1_courses[4] = c_pes1015;
    uetxl_cohort_set_course_list(cn1, cn1_courses);

    memset(&cohort_tmp, 0, sizeof(cohort_tmp));
    cohort_tmp.id           = 2;
    strcpy(cohort_tmp.name, "K68-CN2");
    cohort_tmp.course_num   = 5;
    cohort_tmp.student_num  = 40;
    cn2 = uetxl_cohort_add(cohort_tmp);
    cn2_courses[0] = c_int2204; cn2_courses[1] = c_int2211; cn2_courses[2] = c_int2213;
    cn2_courses[3] = c_int3306; cn2_courses[4] = c_pes1015;
    uetxl_cohort_set_course_list(cn2, cn2_courses);

    memset(&cohort_tmp, 0, sizeof(cohort_tmp));
    cohort_tmp.id           = 5;
    strcpy(cohort_tmp.name, "K68-CN5");
    cohort_tmp.course_num   = 5;
    cohort_tmp.student_num  = 65;
    cn5 = uetxl_cohort_add(cohort_tmp);
    cn5_courses[0] = c_int3111; cn5_courses[1] = c_int3202; cn5_courses[2] = c_int3505;
    cn5_courses[3] = c_mat1093; cn5_courses[4] = c_pes1020;
    uetxl_cohort_set_course_list(cn5, cn5_courses);

    memset(&cohort_tmp, 0, sizeof(cohort_tmp));
    cohort_tmp.id           = 8;
    strcpy(cohort_tmp.name, "K68-CN8");
    cohort_tmp.course_num   = 5;
    cohort_tmp.student_num  = 42;
    cn8 = uetxl_cohort_add(cohort_tmp);
    cn8_courses[0] = c_int2210; cn8_courses[1] = c_int2213; cn8_courses[2] = c_int2214;
    cn8_courses[3] = c_int3306; cn8_courses[4] = c_int3401;
    uetxl_cohort_set_course_list(cn8, cn8_courses);

    memset(&cohort_tmp, 0, sizeof(cohort_tmp));
    cohort_tmp.id           = 10;
    strcpy(cohort_tmp.name, "K68-CN10");
    cohort_tmp.course_num   = 6;
    cohort_tmp.student_num  = 48;
    cn10 = uetxl_cohort_add(cohort_tmp);
    cn10_courses[0] = c_int1008; cn10_courses[1] = c_int2204; cn10_courses[2] = c_int3111;
    cn10_courses[3] = c_int3202; cn10_courses[4] = c_mat1093; cn10_courses[5] = c_pes1020;
    uetxl_cohort_set_course_list(cn10, cn10_courses);

    memset(&cohort_tmp, 0, sizeof(cohort_tmp));
    cohort_tmp.id           = 12;
    strcpy(cohort_tmp.name, "K68-CN12");
    cohort_tmp.course_num   = 4;
    cohort_tmp.student_num  = 40;
    cn12 = uetxl_cohort_add(cohort_tmp);
    cn12_courses[0] = c_int1008; cn12_courses[1] = c_int2210;
    cn12_courses[2] = c_int3401; cn12_courses[3] = c_pes1015;
    uetxl_cohort_set_course_list(cn12, cn12_courses);

    /* Print Input */
    printf("Loaded %d teachers, %d rooms, %d courses, %d cohorts.\n",
           desc.teacher_num, desc.room_num, desc.course_num, desc.cohort_num);

    for (i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("[%s] (%d students, %d courses): ", cohort.name, cohort.student_num, cohort.course_num);
        for (j = 0; j < cohort.course_num; ++j) {
            CourseDef course    = uetxl_course_get(cohort.course_idx_list[j]);
            TeacherDef teacher  = uetxl_teacher_get(course.teacher_idx);
            printf("%s(%s) ", course.name, teacher.name);
            }
        printf("\n");
        }

    /* Solve */
    uetxl_solve();
    timetable = uetxl_get_timetable();

    /* Print Master Timetable */
    printf("\n=== MASTER TIMETABLE (%d entries) ===\n", timetable.len);
    printf("%-5s %-5s | %-10s | %-12s | %-25s\n", "Day", "Slot", "Course", "Room", "Teacher");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < timetable.len; ++i) {
        TimetableEntry entry    = timetable.list[i];
        CourseDef course        = uetxl_course_get(entry.course_idx);
        RoomDef room            = uetxl_room_get(entry.room_idx);
        TeacherDef teacher      = uetxl_teacher_get(course.teacher_idx);

        int day     = uetxl_get_slot_day(entry.slot_idx);
        int slot    = uetxl_get_slot_idx_in_day(entry.slot_idx);

        printf("%-5s %-5d | %-10s | %-12s | %-25s\n",
               day_names[day], slot + 1, course.name, room.name, teacher.name);
        }

    /* Print Timetable per Cohort */
    printf("\n=== COHORT TIMETABLES ===\n");
    for (i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("\n[%s] (%d students):\n", cohort.name, cohort.student_num);

        for (j = 0; j < cohort.course_num; ++j) {
            int target_course_idx = cohort.course_idx_list[j];
            for (k = 0; k < timetable.len; ++k) {
                TimetableEntry entry = timetable.list[k];
                if (entry.course_idx == target_course_idx) {
                    CourseDef course    = uetxl_course_get(entry.course_idx);
                    RoomDef room        = uetxl_room_get(entry.room_idx);
                    TeacherDef teacher  = uetxl_teacher_get(course.teacher_idx);

                    int day     = uetxl_get_slot_day(entry.slot_idx);
                    int slot    = uetxl_get_slot_idx_in_day(entry.slot_idx);

                    printf("  - %-3s Slot %d | %-8s | Room: %-11s | %s\n",
                           day_names[day], slot + 1, course.name, room.name, teacher.name);
                    }
                }
            }
        }

    uetxl_destroy();
    return 0;
    }
