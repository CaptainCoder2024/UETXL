// AI GENERATED EXAMPLE
#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main(void) {
    // Init
    UETXL_Desc desc = {
        .class_num      = 11,
        .teacher_num    = 12,
        .course_num     = 15,
        .cohort_num     = 6,
        .period_per_day = 4, // 2 morning periods + 2 afternoon periods
        .day_num        = 6, // Mon - Sat (24 total periods)
        };
    uetxl_init(desc);

    // Class
    i32 cl_101_gd2 = uetxl_class_add((ClassDef){
        .id             = 1,
        .name           = "101-GD2",
        .type           = CLASS_TYPE_NORMAL,
        .student_cap    = 120,
        });

    i32 cl_205_gd2 = uetxl_class_add((ClassDef){
        .id             = 2,
        .name           = "205-GD2",
        .type           = CLASS_TYPE_NORMAL,
        .student_cap    = 80,
        });

    i32 cl_302_gd3 = uetxl_class_add((ClassDef){
        .id             = 3,
        .name           = "302-GD3",
        .type           = CLASS_TYPE_NORMAL,
        .student_cap    = 70,
        });

    i32 cl_401_g2 = uetxl_class_add((ClassDef){
        .id             = 4,
        .name           = "401-G2",
        .type           = CLASS_TYPE_NORMAL,
        .student_cap    = 60,
        });

    i32 cl_104_gd3 = uetxl_class_add((ClassDef){
        .id             = 5,
        .name           = "104-GD3",
        .type           = CLASS_TYPE_NORMAL,
        .student_cap    = 90,
        });

    i32 cl_pm201_g2 = uetxl_class_add((ClassDef){
        .id             = 6,
        .name           = "PM201-G2",
        .type           = CLASS_TYPE_LAB,
        .student_cap    = 45,
        });

    i32 cl_pm202_g2 = uetxl_class_add((ClassDef){
        .id             = 7,
        .name           = "PM202-G2",
        .type           = CLASS_TYPE_LAB,
        .student_cap    = 45,
        });

    i32 cl_pm305_g2 = uetxl_class_add((ClassDef){
        .id             = 8,
        .name           = "PM305-G2",
        .type           = CLASS_TYPE_LAB,
        .student_cap    = 50,
        });

    i32 cl_pm402_g2 = uetxl_class_add((ClassDef){
        .id             = 9,
        .name           = "PM402-G2",
        .type           = CLASS_TYPE_LAB,
        .student_cap    = 55,
        });

    i32 cl_san_bong = uetxl_class_add((ClassDef){
        .id             = 10,
        .name           = "SAN-BONG",
        .type           = CLASS_TYPE_FIELD,
        .student_cap    = 150,
        });

    i32 cl_nha_thi_dau = uetxl_class_add((ClassDef){
        .id             = 11,
        .name           = "NHA-THI-DAU",
        .type           = CLASS_TYPE_FIELD,
        .student_cap    = 100,
        });

    // Set Class Unavailable
    uetxl_class_set_unavailable(cl_101_gd2, uetxl_get_period(0, 0));    // Mon Period 1 (maintenance)
    uetxl_class_set_unavailable(cl_pm201_g2, uetxl_get_period(2, 2));   // Wed Period 3 (lab upgrade)
    uetxl_class_set_unavailable(cl_san_bong, uetxl_get_period(5, 3));   // Sat Period 4 (event)

    // Teacher
    i32 t_an = uetxl_teacher_add((TeacherDef){
        .id                 = 1,
        .name               = "TS. Nguyen Van An",
        .max_period_per_day = 2,
        });

    i32 t_binh = uetxl_teacher_add((TeacherDef){
        .id                 = 2,
        .name               = "PGS.TS. Tran Thi Binh",
        .max_period_per_day = 2,
        });

    i32 t_cuong = uetxl_teacher_add((TeacherDef){
        .id                 = 3,
        .name               = "ThS. Le Hoang Cuong",
        .max_period_per_day = 3,
        });

    i32 t_dung = uetxl_teacher_add((TeacherDef){
        .id                 = 4,
        .name               = "TS. Pham Minh Dung",
        .max_period_per_day = 2,
        });

    i32 t_ha = uetxl_teacher_add((TeacherDef){
        .id                 = 5,
        .name               = "ThS. Vu Thu Ha",
        .max_period_per_day = 3,
        });

    i32 t_khanh = uetxl_teacher_add((TeacherDef){
        .id                 = 6,
        .name               = "TS. Hoang Quoc Khanh",
        .max_period_per_day = 2,
        });

    i32 t_linh = uetxl_teacher_add((TeacherDef){
        .id                 = 7,
        .name               = "ThS. Dang Tuan Linh",
        .max_period_per_day = 3,
        });

    i32 t_minh = uetxl_teacher_add((TeacherDef){
        .id                 = 8,
        .name               = "ThS. Bui Duc Minh",
        .max_period_per_day = 3,
        });

    i32 t_nam = uetxl_teacher_add((TeacherDef){
        .id                 = 9,
        .name               = "TS. Do Hai Nam",
        .max_period_per_day = 2,
        });

    i32 t_oanh = uetxl_teacher_add((TeacherDef){
        .id                 = 10,
        .name               = "ThS. Ngo Kim Oanh",
        .max_period_per_day = 3,
        });

    i32 t_phong = uetxl_teacher_add((TeacherDef){
        .id                 = 11,
        .name               = "PGS.TS. Dinh Thanh Phong",
        .max_period_per_day = 2,
        });

    i32 t_quyen = uetxl_teacher_add((TeacherDef){
        .id                 = 12,
        .name               = "ThS. Ly Thi Quyen",
        .max_period_per_day = 3,
        });

    // Set Teacher Unavailable
    uetxl_teacher_set_unavailable(t_an, uetxl_get_period(0, 0));    // Mon Period 1
    uetxl_teacher_set_unavailable(t_an, uetxl_get_period(0, 1));    // Mon Period 2
    uetxl_teacher_set_unavailable(t_binh, uetxl_get_period(5, 0));  // Sat Period 1
    uetxl_teacher_set_unavailable(t_cuong, uetxl_get_period(1, 3)); // Tue Period 4

    // Course
    i32 c_int1008 = uetxl_course_add((CourseDef){
        .id                     = 1008,
        .name                   = "INT1008",
        .teacher_idx            = t_cuong,
        .required_class_type    = CLASS_TYPE_LAB,
        .flags                  = COURSE_FLAG_HIGHFAIL,
        .lecture_num            = 1,
        .student_num            = 45,
        });

    i32 c_int2204 = uetxl_course_add((CourseDef){
        .id                     = 2204,
        .name                   = "INT2204",
        .teacher_idx            = t_ha,
        .required_class_type    = CLASS_TYPE_LAB,
        .flags                  = COURSE_FLAG_NORMAL,
        .lecture_num            = 1,
        .student_num            = 45,
        });

    i32 c_int2210 = uetxl_course_add((CourseDef){
        .id                     = 2210,
        .name                   = "INT2210",
        .teacher_idx            = t_an,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT,
        .lecture_num            = 1,
        .student_num            = 60,
        });

    i32 c_int2211 = uetxl_course_add((CourseDef){
        .id                     = 2211,
        .name                   = "INT2211",
        .teacher_idx            = t_binh,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_IMPORTANT,
        .lecture_num            = 1,
        .student_num            = 60,
        });

    i32 c_int2212 = uetxl_course_add((CourseDef){
        .id                     = 2212,
        .name                   = "INT2212",
        .teacher_idx            = t_dung,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_NORMAL,
        .lecture_num            = 1,
        .student_num            = 60,
        });

    i32 c_int2213 = uetxl_course_add((CourseDef){
        .id                     = 2213,
        .name                   = "INT2213",
        .teacher_idx            = t_linh,
        .required_class_type    = CLASS_TYPE_LAB,
        .flags                  = COURSE_FLAG_NORMAL,
        .lecture_num            = 1,
        .student_num            = 45,
        });

    i32 c_int2214 = uetxl_course_add((CourseDef){
        .id                     = 2214,
        .name                   = "INT2214",
        .teacher_idx            = t_khanh,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_HIGHFAIL,
        .lecture_num            = 1,
        .student_num            = 60,
        });

    i32 c_int3306 = uetxl_course_add((CourseDef){
        .id                     = 3306,
        .name                   = "INT3306",
        .teacher_idx            = t_ha,
        .required_class_type    = CLASS_TYPE_LAB,
        .flags                  = COURSE_FLAG_ELECTIVE,
        .lecture_num            = 1,
        .student_num            = 45,
        });

    i32 c_int3401 = uetxl_course_add((CourseDef){
        .id                     = 3401,
        .name                   = "INT3401",
        .teacher_idx            = t_binh,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_ELECTIVE,
        .lecture_num            = 1,
        .student_num            = 60,
        });

    i32 c_int3111 = uetxl_course_add((CourseDef){
        .id                     = 3111,
        .name                   = "INT3111",
        .teacher_idx            = t_nam,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_IMPORTANT,
        .lecture_num            = 2,
        .student_num            = 75,
        });

    i32 c_int3202 = uetxl_course_add((CourseDef){
        .id                     = 3202,
        .name                   = "INT3202",
        .teacher_idx            = t_oanh,
        .required_class_type    = CLASS_TYPE_LAB,
        .flags                  = COURSE_FLAG_NORMAL,
        .lecture_num            = 1,
        .student_num            = 50,
        });

    i32 c_int3505 = uetxl_course_add((CourseDef){
        .id                     = 3505,
        .name                   = "INT3505",
        .teacher_idx            = t_phong,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_HIGHFAIL | COURSE_FLAG_IMPORTANT,
        .lecture_num            = 2,
        .student_num            = 80,
        });

    i32 c_mat1093 = uetxl_course_add((CourseDef){
        .id                     = 1093,
        .name                   = "MAT1093",
        .teacher_idx            = t_quyen,
        .required_class_type    = CLASS_TYPE_NORMAL,
        .flags                  = COURSE_FLAG_HIGHFAIL,
        .lecture_num            = 2,
        .student_num            = 90,
        });

    i32 c_pes1015 = uetxl_course_add((CourseDef){
        .id                     = 1015,
        .name                   = "PES1015",
        .teacher_idx            = t_minh,
        .required_class_type    = CLASS_TYPE_FIELD,
        .flags                  = COURSE_FLAG_NORMAL,
        .lecture_num            = 1,
        .student_num            = 120,
        });

    i32 c_pes1020 = uetxl_course_add((CourseDef){
        .id                     = 1020,
        .name                   = "PES1020",
        .teacher_idx            = t_minh,
        .required_class_type    = CLASS_TYPE_FIELD,
        .flags                  = COURSE_FLAG_ELECTIVE,
        .lecture_num            = 1,
        .student_num            = 95,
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

    printf("Loaded %d classes, %d teachers, %d courses, %d cohorts.\n",
           desc.class_num, desc.teacher_num, desc.course_num, desc.cohort_num);

    for (i32 i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("[%s] (%d students, %d courses): ", cohort.name, cohort.student_num, cohort.course_num);
        for (i32 j = 0; j < cohort.course_num; ++j) {
            CourseDef course    = uetxl_course_get(cohort.course_list[j]);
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
    printf("%-5s %-5s | %-10s | %-12s | %-25s\n", "Day", "Period", "Course", "Class", "Teacher");
    printf("--------------------------------------------------------------------\n");
    for (i32 i = 0; i < timetable.len; ++i) {
        TimetableEntry entry    = timetable.list[i];
        CourseDef course        = uetxl_course_get(entry.course_idx);
        ClassDef class_def      = uetxl_class_get(entry.class_idx);
        TeacherDef teacher      = uetxl_teacher_get(course.teacher_idx);

        i32 day     = uetxl_get_day_from_period(entry.period_idx);
        i32 period  = uetxl_get_period_idx_in_day(entry.period_idx);

        printf("%-5s %-5d | %-10s | %-12s | %-25s\n",
               day_names[day], period + 1, course.name, class_def.name, teacher.name);
        }

    // Print Timetable per Cohort
    printf("\n=== COHORT TIMETABLES ===\n");
    for (i32 i = 0; i < desc.cohort_num; ++i) {
        CohortDef cohort = uetxl_cohort_get(i);
        printf("\n[%s] (%d students):\n", cohort.name, cohort.student_num);

        for (i32 j = 0; j < cohort.course_num; ++j) {
            i32 target_course_idx = cohort.course_list[j];
            for (i32 k = 0; k < timetable.len; ++k) {
                TimetableEntry entry = timetable.list[k];
                if (entry.course_idx == target_course_idx) {
                    CourseDef course    = uetxl_course_get(entry.course_idx);
                    ClassDef class_def  = uetxl_class_get(entry.class_idx);
                    TeacherDef teacher  = uetxl_teacher_get(course.teacher_idx);

                    i32 day     = uetxl_get_day_from_period(entry.period_idx);
                    i32 period  = uetxl_get_period_idx_in_day(entry.period_idx);

                    printf("  - %-3s Period %d | %-8s | Class: %-10s | %s\n",
                           day_names[day], period + 1, course.name, class_def.name, teacher.name);
                    }
                }
            }
        }

    uetxl_destroy();
    return 0;
    }
