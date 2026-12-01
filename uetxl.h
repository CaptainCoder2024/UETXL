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

    i32     max_period_per_day; // if <= 0 -> no period cap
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
    i32     cohort_idx;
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
    i32     teacher_on_same_period_num;
    i32     teacher_on_unavailable_num;
    i32     teacher_over_max_daily_num;
    i32     room_on_same_period_num;
    i32     room_on_unavailable_num;
    i32     room_over_capacity_num;
    i32     course_at_wrong_room_num;
    i32     course_on_unavailable_num;
    i32     cohort_courses_on_same_period_num;
    } TimetableAnalyze;

typedef struct {
    i32     room_num;
    i32     teacher_num;
    i32     course_num;
    i32     cohort_num;

    i32     period_per_day;
    i32     day_num;

    u64     penalty_teacher_on_same_period;
    u64     penalty_teacher_on_unavailable;
    u64     penalty_teacher_over_max_daily;
    u64     penalty_room_on_same_period;
    u64     penalty_room_on_unavailable;
    u64     penalty_room_over_capacity;
    u64     penalty_course_at_wrong_room;
    u64     penalty_course_on_unavailable;
    u64     penalty_cohort_courses_on_same_period;

    i32     solver_max_iter_num;
    i32     solver_tabu_tenure;
    u64     solver_seed;
    } UETXL_Desc;

// FUNCTION *******************************************************
static void         uetxl_init(UETXL_Desc desc);
static void         uetxl_destroy(void);
static void         uetxl_solve(void);
static Timetable    uetxl_get_timetable(void);
static TimetableAnalyze uetxl_analyze_timetable(Timetable *tt); // TODO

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

static void uetxl_set_desc_with_default_penalty(UETXL_Desc *desc) {
    desc->penalty_teacher_on_same_period        = 10000;
    desc->penalty_teacher_on_unavailable        = 10000;
    desc->penalty_teacher_over_max_daily        = 10000;
    desc->penalty_room_on_same_period           = 10000;
    desc->penalty_room_on_unavailable           = 10000;
    desc->penalty_room_over_capacity            = 10000;
    desc->penalty_course_at_wrong_room          = 10000;
    desc->penalty_course_on_unavailable         = 10000;
    desc->penalty_cohort_courses_on_same_period = 10000;
    }

static void uetxl_set_desc_with_default_solver(UETXL_Desc *desc) {
    desc->solver_max_iter_num   = 10;
    desc->solver_tabu_tenure    = 10;
    desc->solver_seed           = 67;
    }

static void uetxl_set_desc_with_default_params(UETXL_Desc *desc) {
    uetxl_set_desc_with_default_penalty(desc);
    uetxl_set_desc_with_default_solver(desc);
    }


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

static u64      penalty_teacher_on_same_period          = 0;
static u64      penalty_teacher_on_unavailable          = 0;
static u64      penalty_teacher_over_max_daily          = 0;
static u64      penalty_room_on_same_period             = 0;
static u64      penalty_room_on_unavailable             = 0;
static u64      penalty_room_over_capacity              = 0;
static u64      penalty_course_at_wrong_room            = 0;
static u64      penalty_course_on_unavailable           = 0;
static u64      penalty_cohort_courses_on_same_period   = 0;

static i32      solver_max_iter_num                     = 0;
static i32      solver_tabu_tenure                      = 0;
static u64      uetxl_rng_state                         = 0;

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

static Timetable sketch_timetable   = {0};
static Timetable solution_timetable = {0};

static i32  *teacher_num_on_period_buf          = NULL;
static i32  *room_num_on_period_buf             = NULL;
static i32  *cohort_courses_num_on_period_buf   = NULL;
static i32  *teacher_period_num_in_day_buf      = NULL;

static i32  *tabu_until_buf                     = NULL;

static u64  *course_penalty_list                = NULL;
static u64  timetable_penalty                   = 0;

#define DECLARE_MATRIX_2D(name, buf, y)     i32 (*name)[y]     = (i32 (*)[y])     (buf)
#define DECLARE_MATRIX_3D(name, buf, y, z)  i32 (*name)[y][z]  = (i32 (*)[y][z])  (buf)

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

    return (void *)((char *)a->buf + offset);
    }

static void *arena_alloc(Arena *a,
                         usize size) {
    return arena_alloc_aligned(a, size, UETXL_MAX_ALIGN);
    }

static void mask_set(u64 *mask, i32 p, bool v) {
    assert(p >= 0 && p < 64);
    *mask = (*mask & ~(1ULL << p)) | ((u64)v << p);
    }

static bool mask_get(u64 mask, i32 p) {
    assert(p >= 0 && p < 64);
    return ((mask >> p) & 1ULL) != 0;
    }

static u64 uetxl_rng_next(void) {
    uetxl_rng_state ^= uetxl_rng_state << 13;
    uetxl_rng_state ^= uetxl_rng_state >> 7;
    uetxl_rng_state ^= uetxl_rng_state << 17;
    return uetxl_rng_state;
    }

// DEFINITIONS ****************************************************
static i32 uetxl_add_room(RoomDef room_def) {
    assert(room_def_list.len < room_def_list.cap);
    assert(room_def.type != 0);

    i32 idx                     = room_def_list.len++;
    room_def_list.buf[idx]      = room_def;

    return idx;
    }

static i32 uetxl_add_teacher(TeacherDef teacher_def) {
    assert(teacher_def_list.len < teacher_def_list.cap);

    i32 idx                     = teacher_def_list.len++;
    teacher_def_list.buf[idx]   = teacher_def;

    if (teacher_def.max_period_per_day <= 0) {
        teacher_def_list.buf[idx].max_period_per_day    = period_per_day;
        }

    return idx;
    }

static i32 uetxl_add_course(CourseDef course_def) {
    assert(course_def_list.len < course_def_list.cap);

    course_def.cohort_idx       = -1;
    i32 idx                     = course_def_list.len++;
    course_def_list.buf[idx]    = course_def;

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
    assert(period_num <= 64);

    penalty_teacher_on_same_period        = desc.penalty_teacher_on_same_period;
    penalty_teacher_on_unavailable        = desc.penalty_teacher_on_unavailable;
    penalty_teacher_over_max_daily        = desc.penalty_teacher_over_max_daily;
    penalty_room_on_same_period           = desc.penalty_room_on_same_period;
    penalty_room_on_unavailable           = desc.penalty_room_on_unavailable;
    penalty_room_over_capacity            = desc.penalty_room_over_capacity;
    penalty_course_at_wrong_room          = desc.penalty_course_at_wrong_room;
    penalty_course_on_unavailable         = desc.penalty_course_on_unavailable;
    penalty_cohort_courses_on_same_period = desc.penalty_cohort_courses_on_same_period;

    solver_max_iter_num     = desc.solver_max_iter_num;
    solver_tabu_tenure      = desc.solver_tabu_tenure;
    uetxl_rng_state         = desc.solver_seed > 0 ? desc.solver_seed : 67;

    usize room_def_list_size            = room_num * sizeof(RoomDef);
    usize teacher_def_list_size         = teacher_num * sizeof(TeacherDef);
    usize course_def_list_size          = course_num * sizeof(CourseDef);
    usize cohort_course_idx_store_size  = cohort_num * course_num * sizeof(i32);
    usize cohort_def_list_size          = cohort_num * sizeof(CohortDef);
    usize timetable_size                = course_num * sizeof(TimetableEntry);

    usize teacher_num_on_period_size        = teacher_num * period_num * sizeof(i32);
    usize room_num_on_period_size           = room_num * period_num * sizeof(i32);
    usize cohort_courses_num_on_period_size = cohort_num * period_num * sizeof(i32);
    usize teacher_period_num_in_day_size    = teacher_num * day_num * sizeof(i32);

    usize tabu_until_size                   = course_num * period_num * sizeof(i32);

    usize course_penalty_list_size          = course_num * sizeof(u64);

    // Allocate all the memory needed for the entire system
    usize total_size = 0;

    // room def
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += room_def_list_size;

    // teacher def
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += teacher_def_list_size;

    // course def
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += course_def_list_size;

    // cohort course idx store
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += cohort_course_idx_store_size;

    // cohort def
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += cohort_def_list_size;

    // timetable
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += timetable_size;

    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += timetable_size;

    // more solve buffers
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += teacher_num_on_period_size;

    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += room_num_on_period_size;

    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += cohort_courses_num_on_period_size;

    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += teacher_period_num_in_day_size;

    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += tabu_until_size;

    total_size  = align_up(total_size, UETXL_MAX_ALIGN);
    total_size += course_penalty_list_size;

    //
    total_size  = align_up(total_size, UETXL_MAX_ALIGN);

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

    sketch_timetable.list   = (TimetableEntry *)arena_alloc(&arena, timetable_size);
    sketch_timetable.len    = course_num;

    solution_timetable.list = (TimetableEntry *)arena_alloc(&arena, timetable_size);
    solution_timetable.len  = course_num;

    // solve buffers
    teacher_num_on_period_buf        = (i32 *)arena_alloc(&arena,
                                                         teacher_num_on_period_size);
    room_num_on_period_buf           = (i32 *)arena_alloc(&arena,
                                                         room_num_on_period_size);
    cohort_courses_num_on_period_buf = (i32 *)arena_alloc(&arena,
                                                         cohort_courses_num_on_period_size);
    teacher_period_num_in_day_buf    = (i32 *)arena_alloc(&arena,
                                                         teacher_period_num_in_day_size);

    tabu_until_buf                   = (i32 *)arena_alloc(&arena,
                                                         tabu_until_size);

    course_penalty_list              = (u64 *)arena_alloc(&arena,
                                                         course_penalty_list_size);

    printf("UETXL: Total size: %lf KB\n", (f64)total_size / 1024);
    }

static void uetxl_destroy(void) {
    arena_destroy(&arena);
    }

static void handle_cal_timetable_penalty() {
    memset(teacher_num_on_period_buf,        0,  teacher_num * period_num * sizeof(i32));
    memset(room_num_on_period_buf,           0,  room_num * period_num * sizeof(i32));
    memset(cohort_courses_num_on_period_buf, 0,  cohort_num * period_num * sizeof(i32));
    memset(teacher_period_num_in_day_buf,    0,  teacher_num * day_num * sizeof(i32));

    DECLARE_MATRIX_2D(teacher_num_on_period,
                      teacher_num_on_period_buf,
                      period_num);
    DECLARE_MATRIX_2D(room_num_on_period,
                      room_num_on_period_buf,
                      period_num);
    DECLARE_MATRIX_2D(cohort_courses_num_on_period,
                      cohort_courses_num_on_period_buf,
                      period_num);
    DECLARE_MATRIX_2D(teacher_period_num_in_day,
                      teacher_period_num_in_day_buf,
                      day_num);

    // populate data to matrixes
    for (i32 i = 0; i < sketch_timetable.len; i++) {
        TimetableEntry entry = sketch_timetable.list[i];

        i32 course_idx      = entry.course_idx;
        assert(course_idx >= 0 && course_idx < course_num);
        CourseDef course    = uetxl_get_course(course_idx);

        i32 room_idx        = entry.room_idx;
        i32 teacher_idx     = course.teacher_idx;
        i32 cohort_idx      = course.cohort_idx;
        i32 period          = entry.period;
        i32 day             = uetxl_get_day_from_period(period);
        assert(room_idx >= 0    && room_idx < room_num);
        assert(teacher_idx >= 0 && teacher_idx < teacher_num);
        assert(cohort_idx >= 0  && cohort_idx < cohort_num);
        assert(period >= 0      && period < period_num);

        //
        u64 course_penalty = 0;

        teacher_num_on_period[teacher_idx][period]++;
        teacher_period_num_in_day[teacher_idx][day]++;
        room_num_on_period[room_idx][period]++;
        cohort_courses_num_on_period[cohort_idx][period]++;
        }

    for (i32 i = 0; i < sketch_timetable.len; i++) {
        TimetableEntry entry = sketch_timetable.list[i];

        i32 course_idx      = entry.course_idx;
        CourseDef course    = uetxl_get_course(course_idx);

        i32 room_idx        = entry.room_idx;
        i32 teacher_idx     = course.teacher_idx;
        i32 cohort_idx      = course.cohort_idx;
        i32 period          = entry.period;
        i32 day             = uetxl_get_day_from_period(period);

        RoomDef room        = uetxl_get_room(room_idx);
        TeacherDef teacher  = uetxl_get_teacher(teacher_idx);

        //
        u64 course_penalty = 0;

        // teacher is on same period
        if (teacher_num_on_period[teacher_idx][period] > 0) {
            course_penalty += penalty_teacher_on_same_period;
            }

        // teacher is on unavailable period
        if (mask_get(teacher.unavailable_period_mask, period)) {
            course_penalty += penalty_teacher_on_unavailable;
            }

        // teacher overwork
        if (teacher_period_num_in_day[teacher_idx][day] > teacher.max_period_per_day) {
            course_penalty += penalty_teacher_over_max_daily;
            }

        // room is on same period
        if (room_num_on_period[room_idx][period] > 0) {
            course_penalty += penalty_room_on_same_period;
            }

        // room is on unavailable period
        if (mask_get(room.unavailable_period_mask, period)) {
            course_penalty += penalty_room_on_unavailable;
            }

        // room over capacity
        if (course.student_num > room.student_cap) {
            course_penalty += penalty_room_over_capacity;
            }

        // course at wrong room type
        if (course.required_room_mask != 0
            && (course.required_room_mask & room.type) == 0) {
            course_penalty += penalty_course_at_wrong_room;
            }

        // course is on unavailable period
        if (mask_get(course.unavailable_period_mask, period)) {
            course_penalty += penalty_course_on_unavailable;
            }

        // cohort's courses is on same period
        if (cohort_courses_num_on_period[cohort_idx][period] > 0) {
            course_penalty += penalty_cohort_courses_on_same_period;
            }

        course_penalty_list[course_idx] = course_penalty;
        timetable_penalty += course_penalty;
        }
    }

static u64 handle_re_cal_timetable_penalty_by_change_entry(Timetable *tt, i32 entry_idx) {
    TimetableEntry entry = sketch_timetable.list[entry_idx];

    i32 course_idx      = entry.course_idx;
    assert(course_idx >= 0 && course_idx < course_num);
    CourseDef course    = uetxl_get_course(course_idx);

    i32 room_idx        = entry.room_idx;
    i32 teacher_idx     = course.teacher_idx;
    i32 cohort_idx      = course.cohort_idx;
    i32 period          = entry.period;
    i32 day             = uetxl_get_day_from_period(period);
    assert(room_idx >= 0    && room_idx < room_num);
    assert(teacher_idx >= 0 && teacher_idx < teacher_num);
    assert(cohort_idx >= 0  && cohort_idx < cohort_num);
    assert(period >= 0      && period < period_num);

    RoomDef room        = uetxl_get_room(room_idx);
    TeacherDef teacher  = uetxl_get_teacher(teacher_idx);

    //
    u64 course_penalty = 0;

    }

static void uetxl_solve(void) {
    u64 solution_penalty = UINT64_MAX;

    memset(tabu_until_buf, 0, course_num * period_num * sizeof(i32));
    DECLARE_MATRIX_2D(tabu_until,
                      tabu_until_buf,
                      period_num);

    memset(course_penalty_list, 0, course_num * sizeof(u64));

    // init solution
    sketch_timetable.len = course_num;
    for (i32 c = 0; c < course_num; c++) {
        sketch_timetable.list[c].course_idx = c;
        uetxl_rng_next();
        sketch_timetable.list[c].room_idx   = uetxl_rng_state % room_num;
        uetxl_rng_next();
        sketch_timetable.list[c].period     = uetxl_rng_state % period_num;
        }
    handle_cal_timetable_penalty();

    // // tabu search
    // for (i32 tabu_iter = 0;
    //     tabu_iter < solver_max_iter_num && solution_penalty > 0;
    //     tabu_iter++) {
    //     u64 best_penalty    = UINT64_MAX;
    //     i32 best_course     = 0;
    //     i32 best_room       = 0;
    //     i32 best_period     = 0;
    //
    //     // try re-assign a course to a now room/period
    //     for (i32 c = 0; c < course_num; c++) {
    //         i32 original_r = sketch_timetable.list[c].room_idx;
    //         i32 original_p = sketch_timetable.list[c].period;
    //
    //         for (i32 r = 0; r < room_num; r++) {
    //             for (i32 p = 0; p < period_num; p++) {
    //                 if (r == original_r && p == original_p) { continue; }
    //
    //                 sketch_timetable.list[c].room_idx   = r;
    //                 sketch_timetable.list[c].period     = p;
    //
    //                 u64 penalty = cal_timetable_penalty(&sketch_timetable);
    //
    //                 bool is_tabu        = tabu_until[c][p] > tabu_iter;
    //                 bool is_aspiration  = penalty < solution_penalty;
    //
    //                 if ((!is_tabu || is_aspiration) // if aspiration then it is ok even on tabu
    //                     && penalty < best_penalty) {
    //                     best_penalty    = penalty;
    //                     best_course     = c;
    //                     best_room       = r;
    //                     best_period     = p;
    //                     }
    //                 }
    //             }
    //
    //         sketch_timetable.list[c].room_idx   = original_r;
    //         sketch_timetable.list[c].period     = original_p;
    //         }
    //
    //     i32 old_period = sketch_timetable.list[best_course].period;
    //     tabu_until[best_course][old_period] = tabu_iter + solver_tabu_tenure;
    //
    //     sketch_timetable.list[best_course].room_idx = best_room;
    //     sketch_timetable.list[best_course].period   = best_period;
    //
    //     if (best_penalty < solution_penalty) {
    //         solution_penalty = best_penalty;
    //         memcpy(solution_timetable.list,
    //                sketch_timetable.list,
    //                sketch_timetable.len * sizeof(TimetableEntry));
    //         }
    //
    //     printf("UETXL: Solution #%3d penalty: %lu\n", tabu_iter, best_penalty);
    //     }

    printf("UETXL: Solution penalty: %lu\n", timetable_penalty);
    }

static Timetable uetxl_get_timetable(void) {
    return solution_timetable;
    }

static TimetableAnalyze uetxl_analyze_timetable(Timetable *tt) {
    TimetableAnalyze res = {0};

    memset(teacher_num_on_period_buf,        0, teacher_num * period_num * sizeof(i32));
    memset(room_num_on_period_buf,           0, room_num * period_num * sizeof(i32));
    memset(cohort_courses_num_on_period_buf, 0, cohort_num * period_num * sizeof(i32));
    memset(teacher_period_num_in_day_buf,    0, teacher_num * day_num * sizeof(i32));

    DECLARE_MATRIX_2D(teacher_num_on_period,
                      teacher_num_on_period_buf,
                      period_num);
    DECLARE_MATRIX_2D(room_num_on_period,
                      room_num_on_period_buf,
                      period_num);
    DECLARE_MATRIX_2D(cohort_courses_num_on_period,
                      cohort_courses_num_on_period_buf,
                      period_num);
    DECLARE_MATRIX_2D(teacher_period_num_in_day,
                      teacher_period_num_in_day_buf,
                      day_num);

    for (i32 i = 0; i < tt->len; i++) {
        TimetableEntry e    = tt->list[i];

        i32 course_idx      = e.course_idx;
        assert(course_idx >= 0 && course_idx < course_num);
        CourseDef course    = uetxl_get_course(course_idx);

        i32 room_idx        = e.room_idx;
        i32 teacher_idx     = course.teacher_idx;
        i32 cohort_idx      = course.cohort_idx;
        i32 period          = e.period;
        i32 day             = uetxl_get_day_from_period(period);

        assert(room_idx >= 0 && room_idx < room_num);
        assert(teacher_idx >= 0 && teacher_idx < teacher_num);
        assert(period >= 0 && period < period_num);

        RoomDef room        = uetxl_get_room(room_idx);
        TeacherDef teacher  = uetxl_get_teacher(teacher_idx);

        if (teacher_num_on_period[teacher_idx][period] > 0) {
            res.teacher_on_same_period_num++;
            }
        teacher_num_on_period[teacher_idx][period]++;

        if (mask_get(teacher.unavailable_period_mask, period)) {
            res.teacher_on_unavailable_num++;
            }

        teacher_period_num_in_day[teacher_idx][day]++;

        if (room_num_on_period[room_idx][period] > 0) {
            res.room_on_same_period_num++;
            }
        room_num_on_period[room_idx][period]++;

        if (mask_get(room.unavailable_period_mask, period)) {
            res.room_on_unavailable_num++;
            }

        if (course.student_num > room.student_cap) {
            res.room_over_capacity_num++;
            }

        if (course.required_room_mask != 0
            && (course.required_room_mask & room.type) == 0) {
            res.course_at_wrong_room_num++;
            }

        if (mask_get(course.unavailable_period_mask, period)) {
            res.course_on_unavailable_num++;
            }

        if (cohort_idx >= 0) {
            assert(cohort_idx < cohort_num);
            if (cohort_courses_num_on_period[cohort_idx][period] > 0) {
                res.cohort_courses_on_same_period_num++;
                }
            cohort_courses_num_on_period[cohort_idx][period]++;
            }
        }

    for (i32 t = 0; t < teacher_num; t++) {
        TeacherDef teacher = uetxl_get_teacher(t);
        assert(teacher.max_period_per_day > 0 && teacher.max_period_per_day <= period_per_day);
        for (i32 d = 0; d < day_num; d++) {
            i32 num = teacher_period_num_in_day[t][d];
            if (num > teacher.max_period_per_day) {
                res.teacher_over_max_daily_num += (num - teacher.max_period_per_day);
                }
            }
        }

    return res;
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
