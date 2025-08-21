//Code Llama-13B DATASET v1.0 Category: Error handling ; Style: Cryptic
/* Cryptic Error Handling Example Program */

#include <stdio.h>
#include <stdlib.h>

int main() {
  int a, b, c, d, e;
  char ch;

  /* Initialize variables */
  a = 5;
  b = 10;
  c = 0;
  d = 15;
  e = 20;
  ch = 'a';

  /* Perform arithmetic operations */
  a = a + b;
  c = a - b;
  d = c * d;
  e = d / e;
  ch = ch + 1;

  /* Check for errors */
  if (a == 0) {
    printf("Error: a cannot be 0\n");
    return 1;
  }
  if (c < 0) {
    printf("Error: c cannot be negative\n");
    return 2;
  }
  if (d == 0) {
    printf("Error: d cannot be 0\n");
    return 3;
  }
  if (e > 25) {
    printf("Error: e cannot be greater than 25\n");
    return 4;
  }
  if (ch != 'a') {
    printf("Error: ch must be 'a'\n");
    return 5;
  }

  /* Print final results */
  printf("a = %d\n", a);
  printf("c = %d\n", c);
  printf("d = %d\n", d);
  printf("e = %d\n", e);
  printf("ch = %c\n", ch);

  return 0;
}