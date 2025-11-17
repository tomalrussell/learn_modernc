#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <tgmath.h>

int main(int argc, char *argv[argc + 1]) {
  for (int i = 1; i < argc; ++i) {
    unsigned long a = labs(strtoumax(argv[i], nullptr, 10));

    printf("%ld:", a);
    long factor = 2;
    long maxfactor = labs(sqrtl(a));
    while (true) {
      ldiv_t dv = ldiv(a, factor);
      if (dv.rem == 0) {
        printf(" %ld", factor);
        a = dv.quot;
        if (a == 1) {
          break;
        }
      } else {
        if (factor > maxfactor) {
          printf(" %ld", a);
          break;
        }
        ++factor;
      }
    }
    printf("\n");
  }
  return EXIT_SUCCESS;
}
