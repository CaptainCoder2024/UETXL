#ifndef UETXL_H
#define UETXL_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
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
    CLASS_TYPE_NORMAL = 0,
    CLASS_TYPE_LAB,
    CLASS_TYPE_FIELD,
    } CLASS_TYPE;

typedef enum {
    COURSE_FLAG_NORMAL = 0,
    COURSE_FLAG_ELECTIVE,
    COURSE_FLAG_IMPORTANT,
    COURSE_FLAG_HIGHFAIL,
    } COURSE_FLAG;

// Defs
typedef struct {
    i64         id;
    char        name[64];

    CLASS_TYPE  type;
    i32         student_cap;
    u64         unavailable_period_mask;
    } ClassDef;

typedef struct {
    i64     id;
    char    name[64];

    i32     max_period_per_day;
    u64     unavailable_period_mask;
    } TeacherDef;

typedef struct {
    i64         id;
    char        name[64];
    i32         lecture_idx;

    i32         teacher_idx;
    CLASS_TYPE  required_class_type;
    u64         unavailable_period_mask;
    u64         flags;
    i32         student_num;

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
    i32     class_idx;
    i32     period_idx;
    } TimetableEntry;

typedef struct {
    TimetableEntry  *list;
    i32             len;
    } Timetable;

typedef struct {
    i32     class_num;
    i32     teacher_num;
    i32     course_num;
    i32     cohort_num;

    i32     period_per_day;
    i32     day_num;

    f32     teacher_same_period_penalty;
    f32     teacher_unavailable_penalty;
    f32     class_same_period_penalty;
    f32     class_unavailable_penalty;
    f32     course_wrong_class_penalty;
    } UETXL_Desc;

#define UETXL_DEFAULT_TEACHER_SAME_PERIOD_PENALTY 1e6
#define UETXL_DEFAULT_TEACHER_UNAVAILABLE_PENALTY 1e6
#define UETXL_DEFAULT_CLASS_SAME_PERIOD_PENALTY 1e6
#define UETXL_DEFAULT_CLASS_UNAVAILABLE_PENALTY 1e6
#define UETXL_DEFAULT_COURSE_WRONG_CLASS_PENALTY 1e6

// FUNCTION *******************************************************
static void         uetxl_init(UETXL_Desc desc);
static void         uetxl_destroy(void);
static void         uetxl_solve(void);
static Timetable    uetxl_get_timetable(void);

static i32          uetxl_class_add(ClassDef class_def);
static i32          uetxl_teacher_add(TeacherDef teacher_def);
static i32          uetxl_course_add(CourseDef course_def);
static i32          uetxl_cohort_add(CohortDef cohort_def);

static ClassDef     uetxl_class_get(i32 idx);
static TeacherDef   uetxl_teacher_get(i32 idx);
static CourseDef    uetxl_course_get(i32 idx);
static CohortDef    uetxl_cohort_get(i32 idx);

static void         uetxl_cohort_set_course_list(i32 idx,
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

static i32      class_num       = 0;
static i32      teacher_num     = 0;
static i32      course_num      = 0;
static i32      cohort_num      = 0;

static i32      period_per_day  = 0;
static i32      day_num         = 0;
static i32      period_num      = 0;

static f32      teacher_same_period_penalty     = 0;
static f32      teacher_unavailable_penalty     = 0;
static f32      class_same_period_penalty       = 0;
static f32      class_unavailable_penalty       = 0;
static f32      course_wrong_class_penalty      = 0;

typedef struct {
    ClassDef    *buf;
    i32         len;
    i32         cap;
    } ClassDefList;
static ClassDefList class_def_list = {0};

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

// DEFINITIONS ****************************************************
static i32 uetxl_class_add(ClassDef class_def) {
    assert(class_def_list.len < class_def_list.cap);

    i32 idx                     =   class_def_list.len++;
    class_def_list.buf[idx]     =   class_def;

    return idx;
    }

static i32 uetxl_teacher_add(TeacherDef teacher_def) {
    assert(teacher_def_list.len < teacher_def_list.cap);

    i32 idx                     =   teacher_def_list.len;
    teacher_def_list.buf[idx]   =   teacher_def;

    teacher_def_list.len++;

    return idx;
    }

static i32 uetxl_course_add(CourseDef course_def) {
    assert(course_def_list.len < course_def_list.cap);

    i32 idx                     =   course_def_list.len;
    course_def_list.buf[idx]    =   course_def;

    course_def_list.len++;

    return idx;
    }

static i32 uetxl_cohort_add(CohortDef cohort_def) {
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

static ClassDef uetxl_class_get(i32 idx) {
    assert(idx >= 0 && idx < class_def_list.len);
    return class_def_list.buf[idx];
    }

static TeacherDef uetxl_teacher_get(i32 idx) {
    assert(idx >= 0 && idx < teacher_def_list.len);
    return teacher_def_list.buf[idx];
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

    memcpy(cohort_def.course_list,
           course_list_buf,
           cohort_def.course_num * sizeof(i32));

    for (i32 i = 0; i < cohort_def.course_num; i++) {
        course_def_list.buf[course_list_buf[i]].cohort_idx = idx;
        }
    }

// UETXL **********************************************************
static void uetxl_init(UETXL_Desc desc) {
    class_num       = desc.class_num;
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
    class_same_period_penalty       =   desc.class_same_period_penalty > 0 ?
                                            desc.class_same_period_penalty
                                        :   UETXL_DEFAULT_CLASS_SAME_PERIOD_PENALTY;
    class_unavailable_penalty       =   desc.class_unavailable_penalty > 0 ?
                                            desc.class_unavailable_penalty
                                        :   UETXL_DEFAULT_CLASS_UNAVAILABLE_PENALTY;
    course_wrong_class_penalty      =   desc.course_wrong_class_penalty > 0 ?
                                            desc.course_wrong_class_penalty
                                        :   UETXL_DEFAULT_COURSE_WRONG_CLASS_PENALTY;

    usize class_def_list_size           = desc.class_num * sizeof(ClassDef);
    usize teacher_def_list_size         = desc.teacher_num * sizeof(TeacherDef);
    usize course_def_list_size          = desc.course_num * sizeof(CourseDef);
    usize cohort_course_idx_store_size  = desc.cohort_num * desc.course_num * sizeof(i32);
    usize cohort_def_list_size          = desc.cohort_num * sizeof(CohortDef);
    usize timetable_size                = desc.course_num * sizeof(TimetableEntry);

    // Allocate all the memory needed for the entire system
    usize total_size = 0;

    // class def
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  class_def_list_size;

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

    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);

    arena_init(&arena, total_size);

    // Systems
    class_def_list.buf      = (ClassDef *)arena_alloc(&arena, class_def_list_size);
    class_def_list.len      = 0;
    class_def_list.cap      = class_num;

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
    }

static void uetxl_destroy(void) {
    arena_destroy(&arena);
    }

static void uetxl_solve(void) {
    // FIXME just test
    for (i32 i = 0; i < timetable.len; i++) {
        TimetableEntry *entry       = &timetable.list[i];
        entry->course_idx           = i;
        entry->class_idx            = i % class_num;
        entry->period_idx           = i % period_num;
        }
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
