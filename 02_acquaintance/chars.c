#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[argc + 1]) {
  long double π = acosl(-1);
  printf("π is defined as %.64Lf", π);
  return EXIT_SUCCESS;
}
