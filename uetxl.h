#ifndef UETXL_H
#define UETXL_H

#include <assert.h>
#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================================================================
// DEFINE
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;

typedef size_t usize;
typedef ptrdiff_t isize;
typedef uintptr_t uptr;
typedef intptr_t iptr;

// ============================================================================================================================
// STRUCTS

// Algorithm
typedef struct {
    void *buf;
    usize cap;
    usize offset;
} Arena;

// Course
typedef struct {
    i32 id;
    char code[16];
    i32 flag;
} Course;

typedef i32 CourseIdx;

typedef struct {
    Course *buf;
    i32 len, cap;
} CourseList;

// Lecture
typedef struct {
    CourseIdx course_idx;
} Lecture;

// Teacher
typedef struct {
    int _placeholder;
} Teacher;

// Cohort
typedef struct {
    int _placeholder;
} Cohort;

// UETXL
typedef struct {
    i32 course_num;
} UETXLDesc;

// ============================================================================================================================
// FUNCTIONS
static void uetxl_init(UETXLDesc desc);

// ============================================================================================================================
// IMPLEMENTATION
// #define UETXL_IMPLEMENTATION // FIXME
#ifdef UETXL_IMPLEMENTATION

// ============================================================================================================================
// GLOBAL STATE
static Arena uetxl_arena = {0};

static CourseList uetxl_course_list = {0};

// ============================================================================================================================
// ALGORITHM
static usize uetxl_align_up(usize offset, usize align) {
    usize mod = offset & (align - 1);
    if (mod != 0) { offset += (align - mod); }
    return offset;
}

static void uetxl_arena_init(Arena *a, usize cap) {
    a->buf = malloc(cap);
    memset(a->buf, 0, cap);
    a->cap = cap;
    a->offset = 0;
}

static void uetxl_arena_destroy(Arena *a) {
    free(a->buf);
    a->buf = NULL;
    a->cap = a->offset = 0;
}

static void *uetxl_arena_alloc_aligned(Arena *a, usize size, usize align) {
    assert(size != 0);
    assert(align != 0 && (align & (align - 1)) == 0);

    usize offset = uetxl_align_up(a->offset, align);
    if (offset + size > a->cap) {
        assert(false);
        return NULL;
    }

    a->offset = offset + size;

    void *ptr = (char *)a->buf + offset;
    return ptr;
}

static void *uetxl_arena_alloc(Arena *a, usize size) {
    return uetxl_arena_alloc_aligned(a, size, alignof(max_align_t));
}

// ============================================================================================================================
// COURSE
static void uetxl_course_list_init(i32 cap) {
    uetxl_course_list.buf = (Course *)uetxl_arena_alloc(&uetxl_arena, cap * sizeof(Course));
    uetxl_course_list.len = 0;
    uetxl_course_list.cap = cap;
}

static void uetxl_course_add(Course course) {
    assert(uetxl_course_list.len < uetxl_course_list.cap);
    uetxl_course_list.buf[uetxl_course_list.len++] = course;
}

// ============================================================================================================================
// UETXL
static void uetxl_init(UETXLDesc desc) {
    // alloc all the memory needed for the whole system
    usize total_size = 0;

    total_size = uetxl_align_up(total_size, alignof(max_align_t));
    total_size += desc.course_num * sizeof(Course);

    total_size = uetxl_align_up(total_size, alignof(max_align_t));

    uetxl_arena_init(&uetxl_arena, total_size);

    // systems
    uetxl_course_list_init(desc.course_num);
}

#endif

#endif
