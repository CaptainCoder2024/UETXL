#include <stdio.h>

#define UETXL_IMPLEMENTATION
#include "uetxl.h"

int main() {
    UETXLDesc desc = {
        .course_num = 10
    };
    uetxl_init(desc);

    printf("hello uetxl");
}
