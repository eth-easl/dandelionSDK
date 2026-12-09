#ifndef _DANDELION_IO_BUFFER_H
#define _DANDELION_IO_BUFFER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

typedef struct IoBuffer {
  const char *ident;
  size_t ident_len;

  void *data;
  size_t data_len;

  size_t key;

  // Logical size of the item, with a meaning chosen by the application. The platform
  // carries it along with the item to later functions and sums it per set for
  // metafunction planners. 0 if not set.
  uint64_t logical_size;
} IoBuffer;

#ifdef __cplusplus
}
#endif

#endif // _DANDELION_IO_H