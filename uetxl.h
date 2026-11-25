#ifndef UETXL_H
#define UETXL_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// MACRO *********************************************************
typedef int8_t      i8;
typedef int16_t     i16;
typedef int32_t     i32;
typedef int64_t     i64;

typedef uint8_t     u8;
typedef uint16_t    u16;
typedef uint32_t    u32;
typedef uint64_t    u64;

typedef size_t      usize;

#define UETXL_MAX_ALIGN 8

// STRUCTURES ****************************************************

// Algorithm
typedef struct {
    void    *buf;
    usize   cap;
    usize   offset;
    } Arena;

// Enums
typedef enum {
    ROOM_TYPE_NORMAL = 0,
    ROOM_TYPE_LAB,
    ROOM_TYPE_FIELD,
    } ROOM_TYPE;

typedef enum {
    COURSE_FLAG_NORMAL = 0,
    COURSE_FLAG_ELECTIVE,
    COURSE_FLAG_IMPORTANT,
    COURSE_FLAG_HIGHFAIL,
    } COURSE_FLAG;

// Defs
typedef struct {
    i64     id;
    char    name[64];

    u64     unavailable_mask;
    i32     max_slot_per_day;
    } TeacherDef;

typedef struct {
    i64         id;
    char        name[64];

    ROOM_TYPE   type;
    i32         student_cap;
    } RoomDef;

typedef struct {
    i64         id;
    char        name[64];

    i32         teacher_idx;
    ROOM_TYPE   required_room_type;
    u64         unavailable_mask;

    i32         idx_in_course_group;
    u64         flags;
    i32         lecture_num;
    i32         student_num;
    } CourseDef;

typedef struct {
    i64     id;
    char    name[64];

    u64     unavailable_mask;

    i32     course_num;
    i32     student_num;

    i32     *course_idx_list; // do not set this during initialization
    } CohortDef;

typedef struct {
    i32     course_idx;
    i32     room_idx;
    i32     slot_idx;
    } TimetableEntry;

typedef struct {
    TimetableEntry  *list;
    i32             len;
    } Timetable;

typedef struct {
    i32     teacher_num;
    i32     room_num;
    i32     course_num;
    i32     cohort_num;

    i32     slot_per_day;
    i32     day_num;
    } UETXL_Desc;

// FUNCTION ******************************************************
static void         uetxl_init(UETXL_Desc desc);
static void         uetxl_destroy(void);
static void         uetxl_solve(void);
static Timetable    uetxl_get_timetable(void);

static i32          uetxl_teacher_add(TeacherDef teacher_def);
static i32          uetxl_room_add(RoomDef room_def);
static i32          uetxl_course_add(CourseDef course_def);
static i32          uetxl_cohort_add(CohortDef cohort_def);

static TeacherDef   uetxl_teacher_get(i32 idx);
static RoomDef      uetxl_room_get(i32 idx);
static CourseDef    uetxl_course_get(i32 idx);
static CohortDef    uetxl_cohort_get(i32 idx);

static void uetxl_cohort_set_course_list(i32 idx,
                                         i32 *course_list_buf);

// helper
static i32  uetxl_get_slot_day(i32 slot_idx);
static i32  uetxl_get_slot_idx_in_day(i32 slot_idx);

// IMPLEMENTATION ************************************************
#define UETXL_IMPLEMENTATION // FIXME
#ifdef UETXL_IMPLEMENTATION

// GLOBAL_STATE
static UETXL_Desc   uetxl_desc      = {0};
static Arena        arena           = {0};

static i32          total_slot_num  = 0;

typedef struct {
    TeacherDef  *buf;
    i32         len;
    i32         cap;
    } TeacherDefList;
static TeacherDefList teacher_def_list = {0};

typedef struct {
    RoomDef     *buf;
    i32         len;
    i32         cap;
    } RoomDefList;
static RoomDefList room_def_list = {0};

typedef struct {
    CourseDef   *buf;
    i32         len;
    i32         cap;
    } CourseDefList;
static CourseDefList course_def_list = {0};

typedef struct {
    i32         *buf;
    i32         cap;
    } CohortCourseIdxStore;
static CohortCourseIdxStore cohort_course_idx_store = {0};

typedef struct {
    CohortDef   *buf;
    i32         len;
    i32         cap;
    } CohortDefList;
static CohortDefList cohort_def_list = {0};

static Timetable uetxl_timetable = {0};

// ALGORITHM
static usize align_up(usize offset,
                      usize align) {
    usize mod = offset & (align - 1);
    if (mod != 0) {
        offset += (align - mod);
        }

    return offset;
    }

static void arena_init(Arena *a,
                       usize cap) {
    a->buf = malloc(cap);
    memset(a->buf, 0, cap);

    a->cap      = cap;
    a->offset   = 0;
    }

static void arena_destroy(Arena *a) {
    free(a->buf);
    a->buf      = NULL;
    a->cap      = 0;
    a->offset   = 0;
    }

static void *arena_alloc_aligned(Arena *a,
                                 usize size,
                                 usize align) {
    usize offset = align_up(a->offset,
                            align);

    assert(size != 0);
    assert(align != 0 && (align & (align - 1)) == 0);

    if (offset + size > a->cap) {
        assert(false);
        return NULL;
        }

    a->offset = offset + size;

    return (void *)((u8 *)a->buf + offset);
    }

static void *arena_alloc(Arena *a, usize size) {
    return arena_alloc_aligned(a, size, UETXL_MAX_ALIGN);
    }

// DEFINITIONS ***************************************************
static i32 uetxl_teacher_add(TeacherDef teacher_def) {
    assert(teacher_def_list.len < teacher_def_list.cap);

    i32 idx                     = teacher_def_list.len++;
    teacher_def_list.buf[idx]   = teacher_def;

    return idx;
    }

static i32 uetxl_room_add(RoomDef room_def) {
    assert(room_def_list.len < room_def_list.cap);

    i32 idx                     = room_def_list.len++;
    room_def_list.buf[idx]      = room_def;

    return idx;
    }

static i32 uetxl_course_add(CourseDef course_def) {
    assert(course_def_list.len < course_def_list.cap);

    i32 idx                     = course_def_list.len++;
    course_def_list.buf[idx]    = course_def;

    return idx;
    }

static i32 uetxl_cohort_add(CohortDef cohort_def) {
    assert(cohort_def_list.len < cohort_def_list.cap);
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    i32 idx                 = cohort_def_list.len++;
    CohortDef *cohort       = &cohort_def_list.buf[idx];

    *cohort                 = cohort_def;
    cohort->course_idx_list = &cohort_course_idx_store.buf[idx * course_def_list.cap];

    return idx;
    }

static TeacherDef uetxl_teacher_get(i32 idx) {
    assert(idx >= 0 && idx < teacher_def_list.len);
    return teacher_def_list.buf[idx];
    }

static RoomDef uetxl_room_get(i32 idx) {
    assert(idx >= 0 && idx < room_def_list.len);
    return room_def_list.buf[idx];
    }

static CourseDef uetxl_course_get(i32 idx) {
    assert(idx >= 0 && idx < course_def_list.len);
    return course_def_list.buf[idx];
    }

static CohortDef uetxl_cohort_get(i32 idx) {
    assert(idx >= 0 && idx < cohort_def_list.len);
    return cohort_def_list.buf[idx];
    }

static void uetxl_cohort_set_course_list(i32 idx,
                                         i32 *course_list_buf) {
    assert(course_list_buf != NULL);

    CohortDef cohort_def = cohort_def_list.buf[idx];
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    memcpy(cohort_def.course_idx_list,
           course_list_buf,
           cohort_def.course_num * sizeof(i32));
    }

// UETXL *********************************************************
static void uetxl_init(UETXL_Desc desc) {
    usize teacher_def_list_size         = desc.teacher_num * sizeof(TeacherDef);
    usize room_def_list_size            = desc.room_num * sizeof(RoomDef);
    usize course_def_list_size          = desc.course_num * sizeof(CourseDef);
    usize cohort_course_idx_store_size  = desc.cohort_num * desc.course_num * sizeof(i32);
    usize cohort_def_list_size          = desc.cohort_num * sizeof(CohortDef);
    usize timetable_size                = desc.course_num * sizeof(TimetableEntry);

    uetxl_desc      = desc;
    total_slot_num  = desc.slot_per_day * desc.day_num;

    // Allocate all the memory needed for the entire system
    usize total_size = 0;

    // teacher def
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  teacher_def_list_size;

    // room def
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  room_def_list_size;

    // course def
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  course_def_list_size;

    // cohort course idx store
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  cohort_course_idx_store_size;

    // cohort def
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  cohort_def_list_size;

    // timetable
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  timetable_size;

    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);

    arena_init(&arena, total_size);

    // Systems
    teacher_def_list.buf    = (TeacherDef *)arena_alloc(&arena, teacher_def_list_size);
    teacher_def_list.len    = 0;
    teacher_def_list.cap    = desc.teacher_num;

    room_def_list.buf       = (RoomDef *)arena_alloc(&arena, room_def_list_size);
    room_def_list.len       = 0;
    room_def_list.cap       = desc.room_num;

    cohort_course_idx_store.buf   = (i32 *)arena_alloc(&arena, cohort_course_idx_store_size);
    cohort_course_idx_store.cap   = desc.cohort_num * desc.course_num;

    course_def_list.buf     = (CourseDef *)arena_alloc(&arena, course_def_list_size);
    course_def_list.len     = 0;
    course_def_list.cap     = desc.course_num;

    cohort_def_list.buf     = (CohortDef *)arena_alloc(&arena, cohort_def_list_size);
    cohort_def_list.len     = 0;
    cohort_def_list.cap     = desc.cohort_num;

    uetxl_timetable.list    = (TimetableEntry *)arena_alloc(&arena, timetable_size);
    uetxl_timetable.len     = desc.course_num;
    }

static void uetxl_destroy(void) {
    arena_destroy(&arena);
    }

static void uetxl_solve(void) {
    // FIXME just test
    for (i32 i = 0; i < uetxl_timetable.len; i++) {
        TimetableEntry *entry   = &uetxl_timetable.list[i];
        entry->course_idx       = i;
        entry->room_idx         = i % uetxl_desc.room_num;
        entry->slot_idx         = i % total_slot_num;
        }
    }

static Timetable uetxl_get_timetable(void) {
    return uetxl_timetable;
    }

// helper
static i32 uetxl_get_slot_day(i32 slot_idx) {
    return slot_idx / uetxl_desc.slot_per_day;
    }

static i32 uetxl_get_slot_idx_in_day(i32 slot_idx) {
    return slot_idx % uetxl_desc.slot_per_day;
    }

#endif

#endif
