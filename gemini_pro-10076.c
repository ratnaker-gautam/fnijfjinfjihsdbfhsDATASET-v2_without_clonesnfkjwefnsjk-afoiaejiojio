//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: relaxed
#include <stdio.h>

int main() {
  // Define some variables
  int a = 10;
  int b = 20;
  int c;

  // Perform some arithmetic operations
  c = a + b;
  printf("The sum of %d and %d is %d\n", a, b, c);

  c = a - b;
  printf("The difference of %d and %d is %d\n", a, b, c);

  c = a * b;
  printf("The product of %d and %d is %d\n", a, b, c);

  c = a / b;
  printf("The quotient of %d divided by %d is %d\n", a, b, c);

  c = a % b;
  printf("The remainder of %d divided by %d is %d\n", a, b, c);

  // Increment and decrement operators
  a++;
  printf("The value of a after increment is %d\n", a);

  b--;
  printf("The value of b after decrement is %d\n", b);

  // Assignment operators
  a += 10;
  printf("The value of a after adding 10 is %d\n", a);

  b -= 5;
  printf("The value of b after subtracting 5 is %d\n", b);

  c *= 2;
  printf("The value of c after multiplying by 2 is %d\n", c);

  c /= 3;
  printf("The value of c after dividing by 3 is %d\n", c);

  c %= 4;
  printf("The value of c after taking the remainder with 4 is %d\n", c);

  // Relational operators
  if (a > b) {
    printf("a is greater than b\n");
  } else {
    printf("a is not greater than b\n");
  }

  if (a < b) {
    printf("a is less than b\n");
  } else {
    printf("a is not less than b\n");
  }

  if (a == b) {
    printf("a is equal to b\n");
  } else {
    printf("a is not equal to b\n");
  }

  if (a >= b) {
    printf("a is greater than or equal to b\n");
  } else {
    printf("a is not greater than or equal to b\n");
  }

  if (a <= b) {
    printf("a is less than or equal to b\n");
  } else {
    printf("a is not less than or equal to b\n");
  }

  // Logical operators
  if (a > 0 && b > 0) {
    printf("Both a and b are positive\n");
  } else {
    printf("Either a or b is not positive\n");
  }

  if (a > 0 || b > 0) {
    printf("Either a or b is positive\n");
  } else {
    printf("Neither a nor b is positive\n");
  }

  if (!a) {
    printf("a is false\n");
  } else {
    printf("a is true\n");
  }

  // Bitwise operators
  a = 5;
  b = 3;

  printf("The bitwise AND of %d and %d is %d\n", a, b, a & b);
  printf("The bitwise OR of %d and %d is %d\n", a, b, a | b);
  printf("The bitwise XOR of %d and %d is %d\n", a, b, a ^ b);
  printf("The bitwise NOT of %d is %d\n", a, ~a);
  printf("The bitwise left shift of %d by 1 is %d\n", a, a << 1);
  printf("The bitwise right shift of %d by 1 is %d\n", a, a >> 1);

  return 0;
}