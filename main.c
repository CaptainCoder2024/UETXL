#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main(void) {
    UETXL_Desc desc = {
        .course_num  = 10,
        .room_num    = 8,
        .teacher_num = 8,
        .major_num   = 4
    };
    uetxl_init(desc);

    // Course
    enum {
        COURSE_INT1008 = 0, // Nhập môn lập trình
        COURSE_INT2204,     // Lập trình hướng đối tượng
        COURSE_INT2210,     // Cấu trúc dữ liệu và giải thuật
        COURSE_INT2211,     // Cơ sở dữ liệu
        COURSE_INT2212,     // Kiến trúc máy tính
        COURSE_INT2213,     // Mạng máy tính
        COURSE_INT2214,     // Nguyên lý hệ điều hành
        COURSE_INT3306,     // Phát triển ứng dụng Web
        COURSE_INT3401,     // Trí tuệ nhân tạo
        COURSE_PES1015,     // Giáo dục thể chất
    };

    course_def_add((CourseDef){ .id = 1008, .code = "INT1008", .require_room_type = ROOM_TYPE_LAB,    .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 2204, .code = "INT2204", .require_room_type = ROOM_TYPE_LAB,    .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 2210, .code = "INT2210", .require_room_type = ROOM_TYPE_NORMAL, .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 2211, .code = "INT2211", .require_room_type = ROOM_TYPE_NORMAL, .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 2212, .code = "INT2212", .require_room_type = ROOM_TYPE_NORMAL, .lecture_num = 1 });
    course_def_add((CourseDef){ .id = 2213, .code = "INT2213", .require_room_type = ROOM_TYPE_LAB,    .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 2214, .code = "INT2214", .require_room_type = ROOM_TYPE_NORMAL, .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 3306, .code = "INT3306", .require_room_type = ROOM_TYPE_LAB,    .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 3401, .code = "INT3401", .require_room_type = ROOM_TYPE_NORMAL, .lecture_num = 2 });
    course_def_add((CourseDef){ .id = 1015, .code = "PES1015", .require_room_type = ROOM_TYPE_FIELD,  .lecture_num = 1 });

    // Room
    room_def_add((RoomDef){ .id = 1, .code = "101-GD2", .type = ROOM_TYPE_NORMAL, .student_cap = 120 });
    room_def_add((RoomDef){ .id = 2, .code = "205-GD2", .type = ROOM_TYPE_NORMAL, .student_cap = 80  });
    room_def_add((RoomDef){ .id = 3, .code = "302-GD3", .type = ROOM_TYPE_NORMAL, .student_cap = 70  });
    room_def_add((RoomDef){ .id = 4, .code = "401-G2",  .type = ROOM_TYPE_NORMAL, .student_cap = 60  });
    room_def_add((RoomDef){ .id = 5, .code = "PM201-G2",.type = ROOM_TYPE_LAB,    .student_cap = 45  });
    room_def_add((RoomDef){ .id = 6, .code = "PM202-G2",.type = ROOM_TYPE_LAB,    .student_cap = 45  });
    room_def_add((RoomDef){ .id = 7, .code = "PM305-G2",.type = ROOM_TYPE_LAB,    .student_cap = 50  });
    room_def_add((RoomDef){ .id = 8, .code = "SAN-BONG",.type = ROOM_TYPE_FIELD,  .student_cap = 150 });

    // Teacher
    teacher_def_add((TeacherDef){ .id = 1, .name = "TS. Nguyen Van An" });
    teacher_def_add((TeacherDef){ .id = 2, .name = "PGS.TS. Tran Thi Binh" });
    teacher_def_add((TeacherDef){ .id = 3, .name = "ThS. Le Hoang Cuong" });
    teacher_def_add((TeacherDef){ .id = 4, .name = "TS. Pham Minh Dung" });
    teacher_def_add((TeacherDef){ .id = 5, .name = "ThS. Vu Thu Ha" });
    teacher_def_add((TeacherDef){ .id = 6, .name = "TS. Hoang Quoc Khanh" });
    teacher_def_add((TeacherDef){ .id = 7, .name = "ThS. Dang Tuan Linh" });
    teacher_def_add((TeacherDef){ .id = 8, .name = "ThS. Bui Duc Minh" });

    // Major
    enum {
        MAJOR_CN1 = 0,
        MAJOR_CN2,
        MAJOR_CN8,
        MAJOR_CN12,
    };

    major_def_add((MajorDef){ .id = 1,  .code = "K68-CN1",  .course_num = 5 });
    CourseDefIdx cn1_courses[] = { COURSE_INT2210, COURSE_INT2211, COURSE_INT2212, COURSE_INT2214, COURSE_PES1015 };
    major_def_set_course_list(MAJOR_CN1, cn1_courses);

    major_def_add((MajorDef){ .id = 2,  .code = "K68-CN2",  .course_num = 5 });
    CourseDefIdx cn2_courses[] = { COURSE_INT2204, COURSE_INT2211, COURSE_INT2213, COURSE_INT3306, COURSE_PES1015 };
    major_def_set_course_list(MAJOR_CN2, cn2_courses);

    major_def_add((MajorDef){ .id = 8,  .code = "K68-CN8",  .course_num = 5 });
    CourseDefIdx cn8_courses[] = { COURSE_INT2210, COURSE_INT2213, COURSE_INT2214, COURSE_INT3306, COURSE_INT3401 };
    major_def_set_course_list(MAJOR_CN8, cn8_courses);

    major_def_add((MajorDef){ .id = 12, .code = "K68-CN12", .course_num = 4 });
    CourseDefIdx cn12_courses[] = { COURSE_INT1008, COURSE_INT2210, COURSE_INT3401, COURSE_PES1015 };
    major_def_set_course_list(MAJOR_CN12, cn12_courses);

    //
    printf("Loaded %d courses, %d rooms, %d teachers, %d majors.\n",
           course_def_list.len, room_def_list.len, teacher_def_list.len, major_def_list.len);

    for (i32 m = 0; m < major_def_list.len; ++m) {
        MajorDef major = major_def_list.buf[m];
        printf("[%s] (%d courses): ", major.code, major.course_num);
        for (i32 c = 0; c < major.course_num; ++c) {
            CourseDefIdx c_idx = major.course_idx_list_buf[c];
            printf("%s ", course_def_list.buf[c_idx].code);
        }
        printf("\n");
    }

    return 0;
}
