#ifndef UETXL_H
#define UETXL_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// MACRO **********************************************************
typedef int8_t      i8;
typedef int16_t     i16;
typedef int32_t     i32;
typedef int64_t     i64;

typedef uint8_t     u8;
typedef uint16_t    u16;
typedef uint32_t    u32;
typedef uint64_t    u64;

typedef float       f32;
typedef double      f64;

typedef size_t      usize;

#define UETXL_MAX_ALIGN 8

// STRUCTS ********************************************************

// Algorithm
typedef struct {
    void    *buf;
    usize   cap;
    usize   offset;
    } Arena;

// Enums
typedef enum {
    ROOM_TYPE_NORMAL    = 1 << 0,
    ROOM_TYPE_LAB       = 1 << 1,
    ROOM_TYPE_FIELD     = 1 << 2,
    } ROOM_TYPE;

typedef enum {
    COURSE_FLAG_NORMAL      = 1 << 0,
    COURSE_FLAG_ELECTIVE    = 1 << 1,
    COURSE_FLAG_IMPORTANT   = 1 << 2,
    COURSE_FLAG_HIGHFAIL    = 1 << 3,
    } COURSE_FLAG;

// Defs
typedef struct {
    i64         id;
    char        name[64];

    ROOM_TYPE   type;
    i32         student_cap;
    u64         unavailable_period_mask;
    } RoomDef;

typedef struct {
    i64     id;
    char    name[64];

    i32     max_period_per_day;
    u64     unavailable_period_mask;
    } TeacherDef;

typedef struct {
    i64     id;
    char    name[64];
    i32     lecture_idx;

    i32     teacher_idx;
    u64     required_room_mask;
    u64     unavailable_period_mask;
    u64     flags;
    i32     student_num;

    // do not set these during initialization
    i32         cohort_idx;
    } CourseDef;

typedef struct {
    i64     id;
    char    name[64];

    i32     course_num;
    i32     student_num;

    // do not set these during initialization
    i32     *course_list;
    } CohortDef;

typedef struct {
    i32     course_idx;
    i32     room_idx;
    i32     period;
    } TimetableEntry;

typedef struct {
    TimetableEntry  *list;
    i32             len;
    } Timetable;

typedef struct {
    i32     room_num;
    i32     teacher_num;
    i32     course_num;
    i32     cohort_num;

    i32     period_per_day;
    i32     day_num;

    f32     teacher_same_period_penalty;
    f32     teacher_unavailable_penalty;
    f32     room_same_period_penalty;
    f32     room_unavailable_penalty;
    f32     course_wrong_room_penalty;
    } UETXL_Desc;

#define UETXL_DEFAULT_TEACHER_SAME_PERIOD_PENALTY 1e6
#define UETXL_DEFAULT_TEACHER_UNAVAILABLE_PENALTY 1e6
#define UETXL_DEFAULT_ROOM_SAME_PERIOD_PENALTY 1e6
#define UETXL_DEFAULT_ROOM_UNAVAILABLE_PENALTY 1e6
#define UETXL_DEFAULT_COURSE_WRONG_ROOM_PENALTY 1e6

// FUNCTION *******************************************************
static void         uetxl_init(UETXL_Desc desc);
static void         uetxl_destroy(void);
static void         uetxl_solve(void);
static Timetable    uetxl_get_timetable(void);

static i32          uetxl_add_room(RoomDef room_def);
static i32          uetxl_add_teacher(TeacherDef teacher_def);
static i32          uetxl_add_course(CourseDef course_def);
static i32          uetxl_add_cohort(CohortDef cohort_def);

static RoomDef      uetxl_get_room(i32 idx);
static TeacherDef   uetxl_get_teacher(i32 idx);
static CourseDef    uetxl_get_course(i32 idx);
static CohortDef    uetxl_get_cohort(i32 idx);

static void         uetxl_set_cohort_course_list(i32 idx,
                                                 i32 *course_list_buf);

// helper
static i32  uetxl_get_day_from_period(i32 period_idx);
static i32  uetxl_get_period_idx_in_day(i32 period_idx);
static i32  uetxl_get_period(i32 day, i32 period_idx_in_day);

// IMPLEMENTATION *************************************************
#define UETXL_IMPLEMENTATION // FIXME
#ifdef UETXL_IMPLEMENTATION

// GLOBAL_STATE
static Arena    arena           = {0};

static i32      room_num        = 0;
static i32      teacher_num     = 0;
static i32      course_num      = 0;
static i32      cohort_num      = 0;

static i32      period_per_day  = 0;
static i32      day_num         = 0;
static i32      period_num      = 0;

static f32      teacher_same_period_penalty     = 0;
static f32      teacher_unavailable_penalty     = 0;
static f32      room_same_period_penalty        = 0;
static f32      room_unavailable_penalty        = 0;
static f32      course_wrong_room_penalty       = 0;

typedef struct {
    RoomDef     *buf;
    i32         len;
    i32         cap;
    } RoomDefList;
static RoomDefList room_def_list = {0};

typedef struct {
    TeacherDef  *buf;
    i32         len;
    i32         cap;
    } TeacherDefList;
static TeacherDefList teacher_def_list = {0};

typedef struct {
    CourseDef   *buf;
    i32         len;
    i32         cap;
    } CourseDefList;
static CourseDefList course_def_list = {0};

typedef struct {
    i32         *buf;
    i32         cap;
    } CohortCourseStore;
static CohortCourseStore cohort_course_store = {0};

typedef struct {
    CohortDef   *buf;
    i32         len;
    i32         cap;
    } CohortDefList;
static CohortDefList cohort_def_list = {0};

static Timetable timetable = {0};

static bool *teacher_at_period_matrix_sketch_buf;
static bool *room_at_period_matrix_sketch_buf;

#define DECLARE_MATRIX_2D(name, buf, y)     bool (*name)[y]     = (bool (*)[y])     (buf)
#define DECLARE_MATRIX_3D(name, buf, y, z)  bool (*name)[y][z]  = (bool (*)[y][z])  (buf)

// ALGORITHM ******************************************************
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
    usize offset = align_up(a->offset, align);

    assert(size != 0);
    assert(align != 0 && (align & (align - 1)) == 0);

    if (offset + size > a->cap) {
        assert(false);
        return NULL;
        }

    a->offset = offset + size;

    return (void *)((u8 *)a->buf + offset);
    }

static void *arena_alloc(Arena *a,
                         usize size) {
    return arena_alloc_aligned(a, size, UETXL_MAX_ALIGN);
    }

static void mask_set(u64 *mask, i32 p, bool v) {
    *mask = (*mask & ~(1LL << p)) | ((u64)v << p);
    }

static bool mask_get(u64 mask, i32 p) {
    assert(p >= 0 && p < 64);
    return ((mask >> p) & 1LL) != 0;
    }

// DEFINITIONS ****************************************************
static i32 uetxl_add_room(RoomDef room_def) {
    assert(room_def_list.len < room_def_list.cap);
    assert(room_def.type != 0);

    i32 idx                     =   room_def_list.len++;
    room_def_list.buf[idx]      =   room_def;

    return idx;
    }

static i32 uetxl_add_teacher(TeacherDef teacher_def) {
    assert(teacher_def_list.len < teacher_def_list.cap);

    i32 idx                     =   teacher_def_list.len;
    teacher_def_list.buf[idx]   =   teacher_def;

    teacher_def_list.len++;

    return idx;
    }

static i32 uetxl_add_course(CourseDef course_def) {
    assert(course_def_list.len < course_def_list.cap);

    i32 idx                     =   course_def_list.len;
    course_def_list.buf[idx]    =   course_def;

    course_def_list.len++;

    return idx;
    }

static i32 uetxl_add_cohort(CohortDef cohort_def) {
    assert(cohort_def_list.len < cohort_def_list.cap);
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    i32 idx                 = cohort_def_list.len;
    CohortDef *cohort       = &cohort_def_list.buf[idx];

    *cohort                 = cohort_def;
    cohort->course_list     = &cohort_course_store.buf[idx * course_def_list.cap];

    cohort_def_list.len++;

    return idx;
    }

static RoomDef uetxl_get_room(i32 idx) {
    assert(idx >= 0 && idx < room_def_list.len);
    return room_def_list.buf[idx];
    }

static TeacherDef uetxl_get_teacher(i32 idx) {
    assert(idx >= 0 && idx < teacher_def_list.len);
    return teacher_def_list.buf[idx];
    }

static CourseDef uetxl_get_course(i32 idx) {
    assert(idx >= 0 && idx < course_def_list.len);
    return course_def_list.buf[idx];
    }

static CohortDef uetxl_get_cohort(i32 idx) {
    assert(idx >= 0 && idx < cohort_def_list.len);
    return cohort_def_list.buf[idx];
    }

static void uetxl_set_cohort_course_list(i32 idx,
                                         i32 *course_list_buf) {
    assert(course_list_buf != NULL);

    CohortDef cohort_def = cohort_def_list.buf[idx];
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    memcpy(cohort_def.course_list,
           course_list_buf,
           cohort_def.course_num * sizeof(i32));

    for (i32 i = 0; i < cohort_def.course_num; i++) {
        course_def_list.buf[course_list_buf[i]].cohort_idx = idx;
        }
    }

// UETXL **********************************************************
static void uetxl_init(UETXL_Desc desc) {
    room_num        = desc.room_num;
    teacher_num     = desc.teacher_num;
    course_num      = desc.course_num;
    cohort_num      = desc.cohort_num;

    period_per_day  = desc.period_per_day;
    day_num         = desc.day_num;
    period_num      = desc.period_per_day * desc.day_num;

    teacher_same_period_penalty     =   desc.teacher_same_period_penalty > 0 ?
                                            desc.teacher_same_period_penalty
                                        :   UETXL_DEFAULT_TEACHER_SAME_PERIOD_PENALTY;
    teacher_unavailable_penalty     =   desc.teacher_unavailable_penalty > 0 ?
                                            desc.teacher_unavailable_penalty
                                        :   UETXL_DEFAULT_TEACHER_UNAVAILABLE_PENALTY;
    room_same_period_penalty        =   desc.room_same_period_penalty > 0 ?
                                            desc.room_same_period_penalty
                                        :   UETXL_DEFAULT_ROOM_SAME_PERIOD_PENALTY;
    room_unavailable_penalty        =   desc.room_unavailable_penalty > 0 ?
                                            desc.room_unavailable_penalty
                                        :   UETXL_DEFAULT_ROOM_UNAVAILABLE_PENALTY;
    course_wrong_room_penalty       =   desc.course_wrong_room_penalty > 0 ?
                                            desc.course_wrong_room_penalty
                                        :   UETXL_DEFAULT_COURSE_WRONG_ROOM_PENALTY;

    usize room_def_list_size            = room_num * sizeof(RoomDef);
    usize teacher_def_list_size         = teacher_num * sizeof(TeacherDef);
    usize course_def_list_size          = course_num * sizeof(CourseDef);
    usize cohort_course_idx_store_size  = cohort_num * course_num * sizeof(i32);
    usize cohort_def_list_size          = cohort_num * sizeof(CohortDef);
    usize timetable_size                = course_num * sizeof(TimetableEntry);

    usize teacher_at_period_matrix_size = teacher_num * period_num;
    usize room_at_period_matrix_size    = room_num * period_num;

    // Allocate all the memory needed for the entire system
    usize total_size = 0;

    // room def
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  room_def_list_size;

    // teacher def
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  teacher_def_list_size;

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

    // sketch matrixes
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  teacher_at_period_matrix_size;

    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  room_at_period_matrix_size;

    //
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);

    arena_init(&arena, total_size);

    // Systems
    room_def_list.buf       = (RoomDef *)arena_alloc(&arena, room_def_list_size);
    room_def_list.len       = 0;
    room_def_list.cap       = room_num;

    teacher_def_list.buf    = (TeacherDef *)arena_alloc(&arena, teacher_def_list_size);
    teacher_def_list.len    = 0;
    teacher_def_list.cap    = teacher_num;

    cohort_course_store.buf = (i32 *)arena_alloc(&arena, cohort_course_idx_store_size);
    cohort_course_store.cap = cohort_num * course_num;

    course_def_list.buf     = (CourseDef *)arena_alloc(&arena, course_def_list_size);
    course_def_list.len     = 0;
    course_def_list.cap     = course_num;

    cohort_def_list.buf     = (CohortDef *)arena_alloc(&arena, cohort_def_list_size);
    cohort_def_list.len     = 0;
    cohort_def_list.cap     = cohort_num;

    timetable.list          = (TimetableEntry *)arena_alloc(&arena, timetable_size);
    timetable.len           = course_num;

    // sketch matrixes
    teacher_at_period_matrix_sketch_buf
        = (bool *)arena_alloc(&arena, teacher_at_period_matrix_size);
    room_at_period_matrix_sketch_buf
        = (bool *)arena_alloc(&arena, room_at_period_matrix_size);
    }

static void uetxl_destroy(void) {
    arena_destroy(&arena);
    }

static f32 cal_timetable_penalty(Timetable *tt) {
    memset(teacher_at_period_matrix_sketch_buf,
           0,
           teacher_num * period_num);
    memset(room_at_period_matrix_sketch_buf,
           0,
           room_num * period_num);

    DECLARE_MATRIX_2D(teacher_at_period_matrix,
                      teacher_at_period_matrix_sketch_buf,
                      period_num);
    DECLARE_MATRIX_2D(room_at_period_matrix,
                      room_at_period_matrix_sketch_buf,
                      period_num);

    f32 total_penalty = 0;
    for (i32 i = 0; i < timetable.len; i++) {
        TimetableEntry e    = timetable.list[i];

        i32 course_idx      = e.course_idx;
        CourseDef course    = uetxl_get_course(course_idx);
        assert(course_idx < course_num);

        i32 room_idx        = e.room_idx;
        i32 teacher_idx     = course.teacher_idx;
        i32 period          = e.period;
        assert(room_idx < room_num);
        assert(teacher_idx < teacher_num);
        assert(period < period_num);

        RoomDef room        = uetxl_get_room(room_idx);
        TeacherDef teacher  = uetxl_get_teacher(course.teacher_idx);

        if (teacher_at_period_matrix[teacher_idx][period]) {
            total_penalty += teacher_same_period_penalty;
            }
        teacher_at_period_matrix[teacher_idx][period] = true;

        if (mask_get(teacher.unavailable_period_mask, period)) {
            total_penalty += teacher_unavailable_penalty;
            }

        if (room_at_period_matrix[room_idx][period]) {
            total_penalty += room_same_period_penalty;
            }
        room_at_period_matrix[room_idx][period] = true;

        if (mask_get(room.unavailable_period_mask, period)) {
            total_penalty += room_unavailable_penalty;
            }

        if (course.required_room_mask != 0
            && (course.required_room_mask & room.type) == 0) {
            total_penalty += course_wrong_room_penalty;
            }
        }

    return total_penalty;
    }

static void uetxl_solve(void) {
    // FIXME just test
    for (i32 i = 0; i < timetable.len; i++) {
        TimetableEntry *entry       = &timetable.list[i];
        entry->course_idx           = i;
        entry->room_idx             = i % room_num;
        entry->period               = i % period_num;
        }
    printf("> %f\n", cal_timetable_penalty(&timetable));
    }

static Timetable uetxl_get_timetable(void) {
    return timetable;
    }

// helper
static i32 uetxl_get_day_from_period(i32 period_idx) {
    return period_idx / period_per_day;
    }

static i32 uetxl_get_period_idx_in_day(i32 period_idx) {
    return period_idx % period_per_day;
    }

static i32 uetxl_get_period(i32 day, i32 period_idx_in_day) {
    return day * period_per_day + period_idx_in_day;
    }

#endif

#endif
