//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: surprised
#include <stdio.h>

int main() {
  int a = 10;
  int b = 20;
  int c;

  // Addition
  c = a + b;
  printf("The sum of %d and %d is %d\n", a, b, c);

  // Subtraction
  c = a - b;
  printf("The difference between %d and %d is %d\n", a, b, c);

  // Multiplication
  c = a * b;
  printf("The product of %d and %d is %d\n", a, b, c);

  // Division
  c = a / b;
  printf("The quotient of %d divided by %d is %d\n", a, b, c);

  // Modulus
  c = a % b;
  printf("The remainder of %d divided by %d is %d\n", a, b, c);

  // Increment
  a++;
  printf("The value of a after increment is %d\n", a);

  // Decrement
  b--;
  printf("The value of b after decrement is %d\n", b);

  // Assignment
  c = a + b;
  printf("The value of c after assignment is %d\n", c);

  // Conditional Assignment
  c = (a > b) ? a : b;
  printf("The greater value between %d and %d is %d\n", a, b, c);

  // Conditional Operator
  (a > b) ? printf("%d is greater than %d\n", a, b) : printf("%d is greater than %d\n", b, a);

  // Bitwise Operators
  c = a & b;
  printf("The bitwise AND of %d and %d is %d\n", a, b, c);

  c = a | b;
  printf("The bitwise OR of %d and %d is %d\n", a, b, c);

  c = a ^ b;
  printf("The bitwise XOR of %d and %d is %d\n", a, b, c);

  // Shift Operators
  c = a << 2;
  printf("The left shift of %d by 2 bits is %d\n", a, c);

  c = a >> 2;
  printf("The right shift of %d by 2 bits is %d\n", a, c);

  // Logical Operators
  (a > b) && (b > 0) ? printf("%d is greater than %d and %d is greater than 0\n", a, b) : printf("The conditions are not met\n");

  (a > b) || (b < 0) ? printf("%d is greater than %d or %d is less than 0\n", a, b) : printf("The conditions are not met\n");

  !(a == b) ? printf("%d is not equal to %d\n", a, b) : printf("The condition is not met\n");

  // Ternary Operator
  c = (a > b) ? a : b;
  printf("The greater value between %d and %d is %d\n", a, b, c);

  // Pointer Arithmetic
  int *ptr;
  int arr[] = {10, 20, 30, 40, 50};

  ptr = arr;
  printf("The value at the pointer address is %d\n", *ptr);

  ptr++;
  printf("The value at the pointer address after increment is %d\n", *ptr);

  ptr += 2;
  printf("The value at the pointer address after adding 2 is %d\n", *ptr);

  return 0;
}