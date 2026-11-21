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
// MACRO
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
// DEFINE

// Algorithm
typedef struct {
    void *buf;
    usize cap;
    usize offset;
} Arena;

// Alias
typedef i32 CourseDefIdx;
typedef i32 RoomDefIdx;
typedef i32 TeacherDefIdx;
typedef i32 MajorDefIdx;
typedef i32 LectureIdx;

// System
typedef struct {
    i32 id;
    char code[16];
    u32 flags;
} CourseDef;

typedef struct {
    i32 id;
    char code[16];
    i32 type;
    i32 cap;
    u32 flags;
} RoomDef;

typedef struct {
    i32 id;
    char name[64];
} TeacherDef;

typedef struct {
    i32 id;
    char code[16];
} MajorDef;

typedef struct {
    int _placeholder;
} Lecture;

// UETXL
typedef struct {
    i32 course_num;
    i32 room_num;
    i32 teacher_num;
    i32 major_num;
} UETXL_Desc;

// ============================================================================================================================
// FUNCTIONS
static void uetxl_init(UETXL_Desc desc);

// ============================================================================================================================
// IMPLEMENTATION
#define UETXL_IMPLEMENTATION // FIXME
#ifdef UETXL_IMPLEMENTATION

// ============================================================================================================================
// GLOBAL STATE
static Arena arena = {0};

typedef struct {
    CourseDef *buf;
    i32 len, cap;
} CourseDefList;
static CourseDefList course_def_list = {0};

typedef struct {
    RoomDef *buf;
    i32 len, cap;
} RoomDefList;
static RoomDefList room_def_list = {0};

typedef struct {
    TeacherDef *buf;
    i32 len, cap;
} TeacherDefList;
static TeacherDefList teacher_def_list = {0};

typedef struct {
    MajorDef *buf;
    i32 len, cap;
} MajorDefList;
static MajorDefList major_def_list = {0};

// ============================================================================================================================
// ALGORITHM
static usize align_up(usize offset, usize align) {
    usize mod = offset & (align - 1);
    if (mod != 0) { offset += (align - mod); }
    return offset;
}

static void arena_init(Arena *a, usize cap) {
    a->buf = malloc(cap);
    memset(a->buf, 0, cap);
    a->cap = cap;
    a->offset = 0;
}

static void arena_destroy(Arena *a) {
    free(a->buf);
    a->buf = NULL;
    a->cap = a->offset = 0;
}

static void *arena_alloc_aligned(Arena *a, usize size, usize align) {
    assert(size != 0);
    assert(align != 0 && (align & (align - 1)) == 0);

    usize offset = align_up(a->offset, align);
    if (offset + size > a->cap) {
        assert(false);
        return NULL;
    }

    a->offset = offset + size;

    void *ptr = (char *)a->buf + offset;
    return ptr;
}

static void *arena_alloc(Arena *a, usize size) {
    return arena_alloc_aligned(a, size, alignof(max_align_t));
}

// ============================================================================================================================
// DEF
static void course_def_add(CourseDef course_def) {
    assert(course_def_list.len < course_def_list.cap);
    course_def_list.buf[course_def_list.len++] = course_def;
}

static void room_def_add(RoomDef room_def) {
    assert(room_def_list.len < room_def_list.cap);
    room_def_list.buf[room_def_list.len++] = room_def;
}

static void teacher_def_add(TeacherDef teacher_def) {
    assert(teacher_def_list.len < teacher_def_list.cap);
    teacher_def_list.buf[teacher_def_list.len++] = teacher_def;
}

static void major_def_add(MajorDef major_def) {
    assert(major_def_list.len < major_def_list.cap);
    major_def_list.buf[major_def_list.len++] = major_def;
}

// ============================================================================================================================
// UETXL
static void uetxl_init(UETXL_Desc desc) {
    // alloc all the memory needed for the whole system
    usize total_size = 0;

    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.course_num * sizeof(CourseDef);

    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.room_num * sizeof(RoomDef);

    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.teacher_num * sizeof(TeacherDef);

    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.major_num * sizeof(MajorDef);

    total_size = align_up(total_size, alignof(max_align_t));

    arena_init(&arena, total_size);

    // systems
    course_def_list.buf = (CourseDef *)arena_alloc(&arena, desc.course_num * sizeof(CourseDef));
    course_def_list.len = 0;
    course_def_list.cap = desc.course_num;

    room_def_list.buf = (RoomDef *)arena_alloc(&arena, desc.room_num * sizeof(RoomDef));
    room_def_list.len = 0;
    room_def_list.cap = desc.room_num;

    teacher_def_list.buf = (TeacherDef *)arena_alloc(&arena, desc.teacher_num * sizeof(TeacherDef));
    teacher_def_list.len = 0;
    teacher_def_list.cap = desc.teacher_num;

    major_def_list.buf = (MajorDef *)arena_alloc(&arena, desc.major_num * sizeof(MajorDef));
    major_def_list.len = 0;
    major_def_list.cap = desc.major_num;
}

#endif

#endif
