#ifndef UETXL_H
#define UETXL_H

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/* MACRO *********************************************************/
typedef unsigned long ulong;
typedef unsigned int uint;

#define UETXL_MAX_ALIGN 8

/* STRUCTURES ****************************************************/

/* Algorithm */
typedef struct {
    void    *buf;
    size_t  cap;
    size_t  offset;
    } Arena;

/* Enums */
typedef enum {
    ROOM_TYPE_NORMAL = 0    ,
    ROOM_TYPE_LAB           ,
    ROOM_TYPE_FIELD
    } ROOM_TYPE;

typedef enum {
    COURSE_FLAG_NORMAL = 0  ,
    COURSE_FLAG_ELECTIVE    ,
    COURSE_FLAG_IMPORTANT   ,
    COURSE_FLAG_HIGHFAIL
    } COURSE_FLAG;

/* Defs */
typedef struct {
    long    id;
    char    name[64];

    ulong   unavailable_mask;
    int     max_slot_per_day;
    } TeacherDef;

typedef struct {
    long        id;
    char        name[64];

    ROOM_TYPE   type;
    int         student_cap;
    } RoomDef;

typedef struct {
    long        id;
    char        name[64];

    int         teacher_idx;
    ROOM_TYPE   required_room_type;
    long        unavailable_mask;

    int         idx_in_course_group;
    long        flags;
    int         lecture_num;
    int         student_num;
    } CourseDef;

typedef struct {
    long    id;
    char    name[64];

    long    unavailable_mask;

    int     course_num;
    int     student_num;

    int     *course_idx_list; /* do not set this during initialization */
    } CohortDef;

typedef struct {
    int     course_idx;
    int     room_idx;
    int     slot_idx;
    } TimetableEntry;

typedef struct {
    TimetableEntry  *list;
    int             len;
    } Timetable;

typedef struct {
    int     teacher_num;
    int     room_num;
    int     course_num;
    int     cohort_num;

    int     slot_per_day;
    int     day_num;
    } UETXL_Desc;

/* FUNCTION ******************************************************/
static void         uetxl_init(UETXL_Desc desc);
static void         uetxl_destroy(void);
static void         uetxl_solve(void);
static Timetable    uetxl_get_timetable(void);

static int  uetxl_teacher_add(TeacherDef teacher_def);
static int  uetxl_room_add(RoomDef room_def);
static int  uetxl_course_add(CourseDef course_def);
static int  uetxl_cohort_add(CohortDef cohort_def);

static TeacherDef   uetxl_teacher_get(int idx);
static RoomDef      uetxl_room_get(int idx);
static CourseDef    uetxl_course_get(int idx);
static CohortDef    uetxl_cohort_get(int idx);

static void uetxl_cohort_set_course_list(int idx,
                                         int *course_list_buf);

/* helper */
static int  uetxl_get_slot_day(int slot_idx);
static int  uetxl_get_slot_idx_in_day(int slot_idx);

/* IMPLEMENTATION ************************************************/
#define UETXL_IMPLEMENTATION /* FIXME */
#ifdef UETXL_IMPLEMENTATION

/* GLOBAL_STATE */
static UETXL_Desc   uetxl_desc      = {0};
static Arena        arena           = {0};

static int          total_slot_num  = 0;

typedef struct {
    TeacherDef  *buf;
    int         len;
    int         cap;
    } TeacherDefList;
static TeacherDefList teacher_def_list = {0};

typedef struct {
    RoomDef     *buf;
    int         len;
    int         cap;
    } RoomDefList;
static RoomDefList room_def_list = {0};

typedef struct {
    CourseDef   *buf;
    int         len;
    int         cap;
    } CourseDefList;
static CourseDefList course_def_list = {0};

typedef struct {
    int         *buf;
    int         cap;
    } CohortCourseIdxStore;
static CohortCourseIdxStore cohort_course_idx_store = {0};

typedef struct {
    CohortDef   *buf;
    int         len;
    int         cap;
    } CohortDefList;
static CohortDefList cohort_def_list = {0};

static Timetable uetxl_timetable = {0};

/* ALGORITHM */
static size_t align_up(size_t offset,
                       size_t align) {
    size_t mod = offset & (align - 1);
    if (mod != 0) {
        offset += (align - mod);
        }

    return offset;
    }

static void arena_init(Arena *a,
                       size_t cap) {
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
                                 size_t size,
                                 size_t align) {
    size_t offset = align_up(a->offset, align);

    assert(size != 0);
    assert(align != 0 && (align & (align - 1)) == 0);

    if (offset + size > a->cap) {
        assert(9);
        return NULL;
        }

    a->offset = offset + size;

    return (void *)((char *)a->buf + offset);
    }

static void *arena_alloc(Arena *a, size_t size) {
    return arena_alloc_aligned(a,
                               size,
                               UETXL_MAX_ALIGN);
}

/* DEFINITIONS ***************************************************/
static int uetxl_teacher_add(TeacherDef teacher_def) {
    int idx;

    assert(teacher_def_list.len < teacher_def_list.cap);

    idx = teacher_def_list.len++;
    teacher_def_list.buf[idx] = teacher_def;

    return idx;
    }

static int uetxl_room_add(RoomDef room_def) {
    int idx;

    assert(room_def_list.len < room_def_list.cap);

    idx = room_def_list.len++;
    room_def_list.buf[idx] = room_def;

    return idx;
    }

static int uetxl_course_add(CourseDef course_def) {
    int idx;

    assert(course_def_list.len < course_def_list.cap);

    idx = course_def_list.len++;
    course_def_list.buf[idx] = course_def;

    return idx;
    }

static int uetxl_cohort_add(CohortDef cohort_def) {
    int         idx;
    CohortDef   *cohort_def_ptr;

    assert(cohort_def_list.len < cohort_def_list.cap);
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    idx             = cohort_def_list.len++;
    cohort_def_ptr  = &cohort_def_list.buf[idx];

    *cohort_def_ptr                     = cohort_def;
    cohort_def_ptr->course_idx_list     = &cohort_course_idx_store.buf[idx * course_def_list.cap];

    return idx;
    }

static TeacherDef uetxl_teacher_get(int idx) {
    assert(idx >= 0 && idx < teacher_def_list.len);
    return teacher_def_list.buf[idx];
    }

static RoomDef uetxl_room_get(int idx) {
    assert(idx >= 0 && idx < room_def_list.len);
    return room_def_list.buf[idx];
    }

static CourseDef uetxl_course_get(int idx) {
    assert(idx >= 0 && idx < course_def_list.len);
    return course_def_list.buf[idx];
    }

static CohortDef uetxl_cohort_get(int idx) {
    assert(idx >= 0 && idx < cohort_def_list.len);
    return cohort_def_list.buf[idx];
    }

static void uetxl_cohort_set_course_list(int idx,
                                         int *course_list_buf) {
    CohortDef cohort_def;
    assert(course_list_buf != NULL);

    cohort_def = cohort_def_list.buf[idx];
    assert(cohort_def.course_num <= course_def_list.cap);
    assert(cohort_def.course_num > 0);

    memcpy(cohort_def.course_idx_list,
           course_list_buf,
           cohort_def.course_num * sizeof(int));
    }

/* UETXL *********************************************************/
static void uetxl_init(UETXL_Desc desc) {
    size_t teacher_def_list_size            = desc.teacher_num * sizeof(TeacherDef);
    size_t room_def_list_size               = desc.room_num * sizeof(RoomDef);
    size_t course_def_list_size             = desc.course_num * sizeof(CourseDef);
    size_t cohort_course_idx_store_size     = desc.cohort_num * desc.course_num * sizeof(int);
    size_t cohort_def_list_size             = desc.cohort_num * sizeof(CohortDef);
    size_t timetable_size                   = desc.course_num * sizeof(TimetableEntry);

    size_t total_size;

    uetxl_desc      = desc;
    total_slot_num  = desc.slot_per_day * desc.day_num;

    /* Allocate all the memory needed for the entire system */
    total_size = 0;

    /* teacher def */
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  teacher_def_list_size;

    /* room def */
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  room_def_list_size;

    /* course def */
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  course_def_list_size;

    /* cohort course idx store */
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  cohort_course_idx_store_size;

    /* cohort def */
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  cohort_def_list_size;

    /* timetable */
    total_size  =   align_up(total_size, UETXL_MAX_ALIGN);
    total_size  +=  timetable_size;

    total_size  = align_up(total_size, UETXL_MAX_ALIGN);

    arena_init(&arena, total_size);

    /* Systems */
    teacher_def_list.buf    = (TeacherDef *)arena_alloc(&arena, teacher_def_list_size);
    teacher_def_list.len    = 0;
    teacher_def_list.cap    = desc.teacher_num;

    room_def_list.buf       = (RoomDef *)arena_alloc(&arena, room_def_list_size);
    room_def_list.len       = 0;
    room_def_list.cap       = desc.room_num;

    cohort_course_idx_store.buf   = (int *)arena_alloc(&arena, cohort_course_idx_store_size);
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
    int i;

    /* FIXME just test */
    for (i = 0; i < uetxl_timetable.len; i++) {
        TimetableEntry *entry   = &uetxl_timetable.list[i];
        entry->course_idx       = i;
        entry->room_idx         = i % uetxl_desc.room_num;
        entry->slot_idx         = i % total_slot_num;
        }
    }

static Timetable uetxl_get_timetable(void) {
    return uetxl_timetable;
    }

/* helper */
static int uetxl_get_slot_day(int slot_idx) {
    return slot_idx / uetxl_desc.slot_per_day;
    }

static int uetxl_get_slot_idx_in_day(int slot_idx) {
    return slot_idx % uetxl_desc.slot_per_day;
    }

#endif

#endif
