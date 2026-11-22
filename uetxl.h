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
// MACROS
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
// DEFINES

// Algorithm
typedef struct {
    void *buf;
    usize cap;
    usize offset;
} Arena;

// Aliases
typedef i32 TeacherDefIdx;
typedef i32 RoomDefIdx;
typedef i32 CourseDefIdx;
typedef i32 CohortDefIdx;
typedef i32 LectureIdx;

// Enums
typedef enum {
    ROOM_TYPE_NORMAL = 0,
    ROOM_TYPE_LAB,
    ROOM_TYPE_FIELD
} ROOM_TYPE;

typedef enum {
    COURSE_FLAG_NORMAL = 0,
    COURSE_FLAG_ELECTIVE,
    COURSE_FLAG_IMPORTANT,
    COURSE_FLAG_HIGHFAIL,
} COURSE_FLAG;

// Definitions
typedef struct {
    u64 unavailable_mask;

    i32 max_slot_per_day;

    i64 id;
    char name[64];
} TeacherDef;

typedef struct {
    ROOM_TYPE type;
    i32 student_cap;

    i64 id;
    char name[16];
} RoomDef;

typedef struct {
    TeacherDefIdx teacher_idx;
    ROOM_TYPE required_room_type;
    u64 unavailable_mask;

    i32 idx_in_group;
    u32 flags;
    i32 lecture_num;
    i32 student_num;

    i64 id;
    char name[16];
} CourseDef;

typedef struct {
    u64 unavailable_mask;

    i32 course_num;
    i32 student_num;

    i64 id;
    char name[16];

    CourseDefIdx *course_list; // do not set this during initialization
} CohortDef;

typedef struct {
    CourseDefIdx course_idx;
    RoomDefIdx room_idx;
    i32 slot_idx;
} TimetableEntry;

typedef struct {
    TimetableEntry *list;
    i32 len;
} Timetable;

// UETXL
typedef struct {
    i32 teacher_num;
    i32 room_num;
    i32 course_num;
    i32 cohort_num;

    i32 slot_per_day;
    i32 day_num;
} UETXL_Desc;

// ============================================================================================================================
// FUNCTIONS
static void uetxl_init(UETXL_Desc desc);
static void uetxl_destroy();
static void uetxl_solve();
static Timetable uetxl_get_timetable();

static TeacherDefIdx uetxl_teacher_add(TeacherDef teacher_def);
static RoomDefIdx uetxl_room_add(RoomDef room_def);
static CourseDefIdx uetxl_course_add(CourseDef course_def);
static CohortDefIdx uetxl_cohort_add(CohortDef cohort_def);

static TeacherDef uetxl_teacher_get(TeacherDefIdx idx);
static RoomDef uetxl_room_get(RoomDefIdx idx);
static CourseDef uetxl_course_get(CourseDefIdx idx);
static CohortDef uetxl_cohort_get(CohortDefIdx idx);

static void uetxl_cohort_set_course_list(CohortDefIdx idx, CourseDefIdx *course_list_buf);

// helper
static i32 uetxl_get_slot_day(i32 slot_idx);
static i32 uetxl_get_slot_idx_in_day(i32 slot_idx);

// ============================================================================================================================
// IMPLEMENTATION
#define UETXL_IMPLEMENTATION // FIXME
#ifdef UETXL_IMPLEMENTATION

// ============================================================================================================================
// GLOBAL STATE
static UETXL_Desc uetxl_desc = {0};
static Arena arena = {0};
static i32 total_slot_num = 0;

typedef struct {
    TeacherDef *buf;
    i32 len, cap;
} TeacherDefList;
static TeacherDefList teacher_def_list = {0};

typedef struct {
    RoomDef *buf;
    i32 len, cap;
} RoomDefList;
static RoomDefList room_def_list = {0};

typedef struct {
    CourseDef *buf;
    i32 len, cap;
} CourseDefList;
static CourseDefList course_def_list = {0};

typedef struct {
    CourseDefIdx *buf;
    i32 cap;
} CohortCourseIdxStorage;
static CohortCourseIdxStorage cohort_course_idx_storage = {0};

typedef struct {
    CohortDef *buf;
    i32 len, cap;
} CohortDefList;
static CohortDefList cohort_def_list = {0};

static Timetable uetxl_timetable = {0};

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
// DEFINITIONS
static TeacherDefIdx uetxl_teacher_add(TeacherDef teacher_def) {
    assert(teacher_def_list.len < teacher_def_list.cap);
    TeacherDefIdx idx = teacher_def_list.len++;
    teacher_def_list.buf[idx] = teacher_def;
    return idx;
}

static RoomDefIdx uetxl_room_add(RoomDef room_def) {
    assert(room_def_list.len < room_def_list.cap);
    RoomDefIdx idx = room_def_list.len++;
    room_def_list.buf[idx] = room_def;
    return idx;
}

static CourseDefIdx uetxl_course_add(CourseDef course_def) {
    assert(course_def_list.len < course_def_list.cap);
    CourseDefIdx idx = course_def_list.len++;
    course_def_list.buf[idx] = course_def;
    return idx;
}

static CohortDefIdx uetxl_cohort_add(CohortDef cohort_def) {
    assert(cohort_def_list.len < cohort_def_list.cap);
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    CohortDefIdx idx = cohort_def_list.len++;
    CohortDef *cohort_def_ptr = &cohort_def_list.buf[idx];
    *cohort_def_ptr = cohort_def;
    cohort_def_ptr->course_list = &cohort_course_idx_storage.buf[idx * course_def_list.cap];
    return idx;
}

static TeacherDef uetxl_teacher_get(TeacherDefIdx idx) {
    assert(idx >= 0 && idx < teacher_def_list.len);
    return teacher_def_list.buf[idx];
}

static RoomDef uetxl_room_get(RoomDefIdx idx) {
    assert(idx >= 0 && idx < room_def_list.len);
    return room_def_list.buf[idx];
}

static CourseDef uetxl_course_get(CourseDefIdx idx) {
    assert(idx >= 0 && idx < course_def_list.len);
    return course_def_list.buf[idx];
}

static CohortDef uetxl_cohort_get(CohortDefIdx idx) {
    assert(idx >= 0 && idx < cohort_def_list.len);
    return cohort_def_list.buf[idx];
}

static void uetxl_cohort_set_course_list(CohortDefIdx idx, CourseDefIdx *course_list_buf) {
    assert(course_list_buf != NULL);

    CohortDef cohort_def = cohort_def_list.buf[idx];
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    memcpy(cohort_def.course_list, course_list_buf, cohort_def.course_num * sizeof(CourseDefIdx));
}

// ============================================================================================================================
// UETXL
static void uetxl_init(UETXL_Desc desc) {
    uetxl_desc = desc;

    total_slot_num = desc.slot_per_day * desc.day_num;

    // Allocate all the memory needed for the entire system
    usize total_size = 0;

    // teacher def
    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.teacher_num * sizeof(TeacherDef);

    // room def
    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.room_num * sizeof(RoomDef);

    // course def
    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.course_num * sizeof(CourseDef);

    // cohort course idx storage
    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.cohort_num * desc.course_num * sizeof(CourseDefIdx);

    // cohort def
    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.cohort_num * sizeof(CohortDef);

    // timetable
    total_size = align_up(total_size, alignof(max_align_t));
    total_size += desc.course_num * sizeof(TimetableEntry);

    //
    total_size = align_up(total_size, alignof(max_align_t));

    arena_init(&arena, total_size);

    // Systems
    teacher_def_list.buf = (TeacherDef *)arena_alloc(&arena, desc.teacher_num * sizeof(TeacherDef));
    teacher_def_list.len = 0;
    teacher_def_list.cap = desc.teacher_num;

    room_def_list.buf = (RoomDef *)arena_alloc(&arena, desc.room_num * sizeof(RoomDef));
    room_def_list.len = 0;
    room_def_list.cap = desc.room_num;

    cohort_course_idx_storage.buf = (CourseDefIdx *)arena_alloc(&arena, desc.cohort_num * desc.course_num * sizeof(CourseDefIdx));
    cohort_course_idx_storage.cap = desc.cohort_num * desc.course_num;

    course_def_list.buf = (CourseDef *)arena_alloc(&arena, desc.course_num * sizeof(CourseDef));
    course_def_list.len = 0;
    course_def_list.cap = desc.course_num;

    cohort_def_list.buf = (CohortDef *)arena_alloc(&arena, desc.cohort_num * sizeof(CohortDef));
    cohort_def_list.len = 0;
    cohort_def_list.cap = desc.cohort_num;

    uetxl_timetable.list = (TimetableEntry *)arena_alloc(&arena, desc.course_num * sizeof(TimetableEntry));
    uetxl_timetable.len = desc.course_num;
}

static void uetxl_destroy() {
    arena_destroy(&arena);
}

static void uetxl_solve() {
    // FIXME just test
    for (i32 i = 0; i < uetxl_timetable.len; i++) {
        TimetableEntry *entry = &uetxl_timetable.list[i];
        entry->course_idx = i;
        entry->room_idx = i % uetxl_desc.room_num;
        entry->slot_idx = i % total_slot_num;
    }
}

static Timetable uetxl_get_timetable() {
    return uetxl_timetable;
}

// helper
static i32 uetxl_get_slot_day(i32 slot_idx) { return slot_idx / uetxl_desc.slot_per_day; }
static i32 uetxl_get_slot_idx_in_day(i32 slot_idx) { return slot_idx % uetxl_desc.slot_per_day; }

#endif

#endif
