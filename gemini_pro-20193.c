//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: introspective
#include <stdio.h>

int main(void) {
  // Declare and initialize variables
  int a = 10, b = 5, c;

  // Perform addition
  c = a + b;
  printf("The sum of %d and %d is %d.\n", a, b, c);

  // Perform subtraction
  c = a - b;
  printf("The difference of %d and %d is %d.\n", a, b, c);

  // Perform multiplication
  c = a * b;
  printf("The product of %d and %d is %d.\n", a, b, c);

  // Perform division
  c = a / b;
  printf("The quotient of %d and %d is %d.\n", a, b, c);

  // Perform modulus
  c = a % b;
  printf("The remainder of %d divided by %d is %d.\n", a, b, c);

  // Perform increment
  a++;
  printf("The value of a after increment is %d.\n", a);

  // Perform decrement
  b--;
  printf("The value of b after decrement is %d.\n", b);

  // Perform comparison
  if (a == b) {
    printf("a is equal to b.\n");
  } else {
    printf("a is not equal to b.\n");
  }

  // Perform logical operators
  if (a > 0 && b > 0) {
    printf("Both a and b are positive.\n");
  } else {
    printf("Either a or b is not positive.\n");
  }

  // Perform bitwise operators
  c = a | b;
  printf("The bitwise OR of %d and %d is %d.\n", a, b, c);

  return 0;
}