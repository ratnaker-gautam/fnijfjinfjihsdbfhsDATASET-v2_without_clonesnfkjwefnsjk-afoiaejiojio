//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <math.h>
#include <stdint.h>
#include <float.h>
#include <stdbool.h>
#include <limits.h>
#include <complex.h>
#include <locale.h>
#include <wchar.h>
#include <errno.h>

int main() {
  // Declare variables
  int a = 10;
  double b = 20.5;
  char c = 'A';
  char *str = "Hello world";

  // Print variables
  printf("a = %d\n", a);
  printf("b = %f\n", b);
  printf("c = %c\n", c);
  printf("str = %s\n", str);

  // Perform operations on variables
  a += 5;
  b *= 2;
  c++;
  strcat(str, "!");

  // Print results
  printf("a + 5 = %d\n", a);
  printf("b * 2 = %f\n", b);
  printf("c++ = %c\n", c);
  printf("strcat(str, \"!\") = %s\n", str);

  // Declare arrays
  int arr1[5] = {1, 2, 3, 4, 5};
  double arr2[5] = {1.1, 2.2, 3.3, 4.4, 5.5};
  char arr3[5] = {'a', 'b', 'c', 'd', 'e'};
  char *arr4[5] = {"Hello", "world", "!", "This", "is"};

  // Print arrays
  printf("arr1 = ");
  for (int i = 0; i < 5; i++) {
    printf("%d ", arr1[i]);
  }
  printf("\n");
  printf("arr2 = ");
  for (int i = 0; i < 5; i++) {
    printf("%f ", arr2[i]);
  }
  printf("\n");
  printf("arr3 = ");
  for (int i = 0; i < 5; i++) {
    printf("%c ", arr3[i]);
  }
  printf("\n");
  printf("arr4 = ");
  for (int i = 0; i < 5; i++) {
    printf("%s ", arr4[i]);
  }
  printf("\n");

  // Perform operations on arrays
  arr1[0] *= 2;
  arr2[1] *= 3;
  arr3[2]++;
  strcat(arr4[4], " a test");

  // Print results
  printf("arr1[0] * 2 = %d\n", arr1[0]);
  printf("arr2[1] * 3 = %f\n", arr2[1]);
  printf("arr3[2]++ = %c\n", arr3[2]);
  printf("strcat(arr4[4], \" a test\") = %s\n", arr4[4]);

  // Declare structures
  struct point {
    int x;
    int y;
  };
  struct point p1;
  p1.x = 10;
  p1.y = 20;

  // Print structure
  printf("p1 = (%d, %d)\n", p1.x, p1.y);

  // Perform operations on structure
  p1.x += 5;
  p1.y *= 2;

  // Print result
  printf("p1 + (5, 10) = (%d, %d)\n", p1.x, p1.y);

  // Declare unions
  union u {
    int i;
    double d;
    char c;
  } u1;
  u1.i = 10;

  // Print union
  printf("u1 = %d\n", u1.i);

  // Perform operations on union
  u1.d = 20.5;

  // Print result
  printf("u1 = %f\n", u1.d);

  // Declare pointers
  int *ptr1 = &a;
  double *ptr2 = &b;
  char *ptr3 = &c;
  char **ptr4 = &str;

  // Print pointers
  printf("ptr1 = %p\n", ptr1);
  printf("ptr2 = %p\n", ptr2);
  printf("ptr3 = %p\n", ptr3);
  printf("ptr4 = %p\n", ptr4);

  // Perform operations on pointers
  *ptr1 += 5;
  *ptr2 *= 2;
  (*ptr3)++;
  **ptr4 = 'H';

  // Print results
  printf("*ptr1 + 5 = %d\n", *ptr1);
  printf("*ptr2 * 2 = %f\n", *ptr2);
  printf("(*ptr3)++ = %c\n", *ptr3);
  printf("**ptr4 = 'H' = %s\n", *ptr4);

  // Declare functions
  int add(int a, int b) {
    return a + b;
  }
  double multiply(double a, double b) {
    return a * b;
  }
  char increment(char c) {
    return c++;
  }
  char *concatenate(char *str1, char *str2) {
    return strcat(str1, str2);
  }

  // Call functions
  int sum = add(a, b);
  double product = multiply(b, c);
  char incremented = increment(c);
  char *concatenated = concatenate(str, "!");

  // Print results
  printf("add(a, b) = %d\n", sum);
  printf("multiply(b, c) = %f\n", product);
  printf("increment(c) = %c\n", incremented);
  printf("concatenate(str, \"!\") = %s\n", concatenated);

  return 0;
}