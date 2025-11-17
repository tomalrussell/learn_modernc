#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[argc + 1]) {
  char buf[30];
  time_t since_epoch = time(nullptr);

  struct tm *time_now = gmtime(&since_epoch);
  strftime(buf, sizeof buf, "%FT%T", time_now);
  puts(buf);

  struct tm *time_local = localtime(&since_epoch);
  strftime(buf, sizeof buf, "%FT%TZ%z", time_local);
  puts(buf);
  return EXIT_SUCCESS;
}
