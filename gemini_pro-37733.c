//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A bunch of silly functions that do nothing useful
int silly_function_1(int a, int b) {
  return a + b - 17;
}

double silly_function_2(double c, double d) {
  return (c * d) / (d - c);
}

char *silly_function_3(char *str) {
  return strcat(str, " and a partridge in a pear tree");
}

// The main function that times the silly functions
int main() {
  // Set up the timing variables
  clock_t start, end;
  double cpu_time_used;

  // Time the first silly function
  start = clock();
  for (int i = 0; i < 1000000; i++) {
    silly_function_1(i, i + 1);
  }
  end = clock();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Silly function 1 took %f seconds to execute.\n", cpu_time_used);

  // Time the second silly function
  start = clock();
  for (int i = 0; i < 1000000; i++) {
    silly_function_2(i, i + 1);
  }
  end = clock();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Silly function 2 took %f seconds to execute.\n", cpu_time_used);

  // Time the third silly function
  start = clock();
  char *str = "Twelve drummers drumming";
  for (int i = 0; i < 1000000; i++) {
    silly_function_3(str);
  }
  end = clock();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Silly function 3 took %f seconds to execute.\n", cpu_time_used);

  return 0;
}