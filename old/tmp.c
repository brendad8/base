
#include <stdio.h>

#define Array(type) \
  struct { \
    type* items; \
    size_t len; \
    size_t cap; \
  }

#define countof(x) (sizeof(x) / sizeof(*x))

int main(void)
{
  int items[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  Array(int) ints = {
    .items = items,
    .len = countof(items),
    .cap = countof(items)
  }; 

  printf("len = %zu, cap = %zu\n", ints.len, ints.cap);

  return 0;
}
