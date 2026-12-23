

#pragma once

/***************************************************************************
 *          DEFINES
 ***************************************************************************/

#define DATETIME_FMT "%d-%02d-%02d %02d:%02d:%02d.%06d"
#define DATETIME_VARG(dt) dt.year, dt.month, dt.day, dt.hour, dt.min, dt.sec, ((1000*dt.msec + dt.usec))

#define DATETIME_DBG_FMT "DateTime {\n  year = %d,\n  month = %02d,\n  day = %02d,\n  hour = %02d,\n  min = %02d,\n  sec = %02d,\n  msec = %d,\n  usec = %d\n}"
#define DATETIME_DBG_VARG(dt) dt.year, dt.month, dt.day, dt.hour, dt.min, dt.sec, dt.msec, dt.usec

/***************************************************************************
 *          TYPES
 ***************************************************************************/

typedef struct
{
    uint16 year;    // [1-65535] 0 = undefined, 1 = 1 AD
    uint16 month;   // [1-12]
    uint16 day;     // [1-31]
    uint16 hour;    // [0-23]
    uint16 min;     // [0-59]
    uint16 sec;     // [0-59]
    uint16 msec;    // [0-999]
    uint16 usec;    // [0-999]

} DateTime;

typedef i64 DenseTime; // micro seconds since 0001-01-01 00:00:00.000

typedef int DayOfWeek;
enum
{
    DOW_SUN = 0,
    DOW_MON,
    DOW_TUE,
    DOW_WED,
    DOW_THU,
    DOW_FRI,
    DOW_SAT,
};


/****************************************************************************
 *          FUNCTIONS
 ****************************************************************************/
              
// platform
DenseTime   dense_time_now_utc       (void);
DenseTime   dense_time_now_local     (void);
DateTime    date_time_now_utc        (void);
DateTime    date_time_now_local      (void);
DateTime    date_time_utc_to_local   (void);
DateTime    date_time_local_to_utc   (void);

 
DenseTime   date_time_to_dense       (DateTime);
DateTime    date_time_from_dense     (DenseTime);
DayOfWeek   date_time_day_of_week    (DateTime);
DateTime    date_time_add_usec       (DateTime, int);
DateTime    date_time_add_msec       (DateTime, int);
DateTime    date_time_add_secs       (DateTime, int);
DateTime    date_time_add_mins       (DateTime, int);
DateTime    date_time_add_days       (DateTime, int);
int         date_time_compare        (DateTime, DateTime);
b32         date_time_equal          (DateTime, DateTime);
b32         date_time_equal_date     (DateTime, DateTime);
i64         date_time_diff           (DateTime, DateTime);
DateTime    date_time_from_unix      (i64);
DenseTime   dense_time_from_unix     (i64);
