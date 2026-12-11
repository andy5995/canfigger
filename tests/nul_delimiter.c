#include "test.h"

// A '\0' delimiter means "no attributes": the whole rest of the line is the
// value. strchr(s, '\0') finds the terminator rather than returning NULL, so
// this used to read past the end of the line buffer (issue #58). strchr()
// converts the delimiter to char, so 256 is a NUL delimiter as well.

static void
check(int delimiter)
{
  struct Canfigger *list =
    canfigger_parse_file(SOURCE_DIR "/multiple_attributes.conf", delimiter);
  assert(list);

  assert(strcmp(list->key, "foo") == 0);
  assert(strcmp(list->value,
                "bar, one , two, three, forty-four,fifty five, six, 7, eight")
         == 0);

  int i = 0;
  while (list)
  {
    assert(list->attributes == NULL);
    canfigger_free_current_key_node_advance(&list);
    i++;
  }

  assert(i == 3);
}

int
main(void)
{
  check('\0');
  check(256);
  return 0;
}
