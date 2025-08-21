//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BILLION 1000000000L

void bench(void (*func)(void), const char *name) {
  struct timespec start, end;
  double time_taken;
  // Warm up
  func();
  // Measure
  clock_gettime(CLOCK_MONOTONIC, &start);
  func();
  clock_gettime(CLOCK_MONOTONIC, &end);
  // Compute the time taken
  time_taken = (end.tv_sec - start.tv_sec) * BILLION;
  time_taken += (end.tv_nsec - start.tv_nsec);
  // Print the results
  printf("%s: %lf ns\n", name, time_taken);
}

void test_memcpy(void) {
  char src[1024], dst[1024];
  memset(src, 'a', sizeof(src));
  memcpy(dst, src, sizeof(src));
}

void test_memmove(void) {
  char src[1024], dst[1024];
  memset(src, 'a', sizeof(src));
  memmove(dst, src, sizeof(src));
}

void test_strcpy(void) {
  char src[1024], dst[1024];
  memset(src, 'a', sizeof(src));
  strcpy(dst, src);
}

void test_strcat(void) {
  char src[1024], dst[1024];
  memset(src, 'a', sizeof(src));
  memset(dst, 'b', sizeof(dst));
  strcat(dst, src);
}

int main(void) {
  bench(test_memcpy, "memcpy");
  bench(test_memmove, "memmove");
  bench(test_strcpy, "strcpy");
  bench(test_strcat, "strcat");
  return 0;
}