#include "../include/dandelion/system/system.h"

#include "system.h"

// The platform reads and writes these structures at fixed offsets, check they
// match its layout (see interface.rs in dandelion). Only checked for 64 bit
// pointers and sizes, the layout all current platforms use.
#if __SIZEOF_POINTER__ == 8 && __SIZEOF_SIZE_T__ == 8
_Static_assert(offsetof(struct dandelion_system_data, abi_version) == 0,
               "abi_version must be the first field");
_Static_assert(offsetof(struct dandelion_system_data, exit_code) == 4,
               "exit_code must directly follow abi_version");
_Static_assert(offsetof(struct dandelion_system_data, heap_begin) == 8,
               "no padding after exit_code");
_Static_assert(sizeof(struct dandelion_system_data) == 72,
               "system data layout differs from the platform");
_Static_assert(offsetof(IoBuffer, logical_size) == 40,
               "logical_size must be the last field of IoBuffer");
_Static_assert(sizeof(IoBuffer) == 48,
               "IoBuffer layout differs from the platform");
#endif

struct dandelion_system_data __dandelion_system_data = {
    .abi_version = DANDELION_ABI_VERSION, // checked by platform before function runs to ensure ABI compatibility
    .exit_code = DANDELION_EXIT_UNINITIALIZED,
    .heap_begin = -1,
    .heap_end = 0,
    .input_sets_len = -1,
    .input_sets = NULL,
    .output_sets_len = -1,
    .output_sets = NULL,
    .input_bufs = NULL,
    .output_bufs = NULL};

void __dandelion_system_init(void) { __dandelion_platform_init(); }

void __dandelion_system_exit(void) { __dandelion_platform_exit(); }

void __dandelion_system_set_thread_pointer(void *ptr) {
  return __dandelion_platform_set_thread_pointer(ptr);
}