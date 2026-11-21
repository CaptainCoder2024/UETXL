#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main() {
    UETXL_Desc desc = {
        .course_num = 10,
        .room_num = 10,
        .teacher_num = 10,
        .major_num = 10
    };
    uetxl_init(desc);

    printf("hello uetxl");
}
