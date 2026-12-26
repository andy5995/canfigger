#include "test.h"

int
main(void)
{
  struct Canfigger *list = canfigger_parse_file("foo", ',');
  assert(list == NULL);
  assert(errno);
  perror(__func__);

  // fopen() accepts a directory on some systems; its size is not usable.
  errno = 0;
  list = canfigger_parse_file(SOURCE_DIR, ',');
  assert(list == NULL);
#ifndef _WIN32
  assert(errno == EISDIR);
#endif

  return 0;
}
