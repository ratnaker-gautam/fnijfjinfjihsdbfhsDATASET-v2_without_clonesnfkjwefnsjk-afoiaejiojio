//LLAMA2-13B DATASET v1.0 Category: Game ; Style: Donald Knuth
//! knuthian.c - A program that demonstrates the beauty of C programming
//!                  in the style of Donald Knuth

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define KNUTH_CONSTANT 0xDEADBEEF

int main() {
  int i, j, k;
  char name[50];
  float pi = 3.14159265358979323846;
  long double x = 0xDEADBEEF1234567890abcdef;
  unsigned char c = 0xA5;

  //! Display a Knuthian greeting
  printf("Hello, world! This is a Knuthian program, %c%c%c\n", c, c, c);

  //! Perform a random act of Knuthian whimsy
  srand(time(NULL));
  k = rand() % 10;
  if (k == 0) {
    printf("Aha! You have triggered the Knuthian randomizer!\n");
  }

  //! Demonstrate the power of C's integer types
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      x = (long double)i * (long double)j;
      printf("%lf x %lf = %lf\n", i, j, x);
    }
  }

  //! Showcase the beauty of C's floating-point arithmetic
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      float y = pi * (float)i / (float)j;
      printf("%.3f x %.3f = %.3f\n", i, j, y);
    }
  }

  //! Exhibit the flexibility of C's string functions
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      strcpy(name, "The quick brown fox jumps over the lazy dog");
      name[j] = 'A' + (i % 26);
      printf("%s\n", name);
    }
  }

  //! Display a Knuthian farewell
  printf("Farewell, gentle reader! May the blessings of the Knuthian "
         "deities be upon you.%c%c%c\n", c, c, c);

  return 0;
}