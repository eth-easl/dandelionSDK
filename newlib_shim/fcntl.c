#include <errno.h>
#include <fcntl.h>
#undef errno
extern int errno;

int fcntl(int fd, int op, ...) {
  (void)fd;
  (void)op;
  switch (op) {
  case F_GETFD:
    return 0;
  case F_SETFD:
    return 0;
  default:
    errno = ENOSYS;
    return -1;
  }
}