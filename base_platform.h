
#pragma once

/****************************************************************************
 *          FUNCTIONS
 ****************************************************************************/

MemoryInfo    plat_mem_get_info            (void);
void*         plat_mem_reserve             (u64 size);
b32           plat_mem_commit              (void* ptr, u64 size);
b32           plat_mem_decommit            (void* ptr, u64 size);
void          plat_mem_release             (void* ptr, u64 size);
            
              
DenseTime     plat_dense_time_now_utc      (void);
DenseTime     plat_dense_time_now_local    (void);
DateTime      plat_date_time_now_utc       (void);
DateTime      plat_date_time_now_local     (void);
DateTime      plat_date_time_utc_to_local  (void);
DateTime      plat_date_time_local_to_utc  (void);

