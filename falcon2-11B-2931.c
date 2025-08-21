//Falcon2-11B DATASET v1.0 Category: Arithmetic ; Style: creative
#include <stdio.h>

int main() {
  // Start with a creative statement about the power of arithmetic
  printf("Numbers are the building blocks of the universe. From simple addition to complex calculus, arithmetic is the language of the cosmos.\n");

  // Calculate the sum of the first 100 natural numbers
  int sum = 0;
  for (int i = 1; i <= 100; i++) {
    sum += i;
  }
  printf("The sum of the first 100 natural numbers is %d\n", sum);

  // Calculate the factorial of 5 using a loop
  int factorial = 1;
  for (int i = 1; i <= 5; i++) {
    factorial *= i;
  }
  printf("The factorial of 5 is %d\n", factorial);

  // Calculate the power of 2 to the 10th power
  int power = 2;
  int exponent = 10;
  int result = 1;
  for (int i = 1; i <= exponent; i++) {
    result *= power;
  }
  printf("The power of 2 to the 10th power is %d\n", result);

  // Calculate the greatest common divisor of 60 and 24 using Euclidean algorithm
  int gcd = 60;
  int divisor = 24;
  while (divisor!= 0) {
    int remainder = gcd % divisor;
    gcd = divisor;
    divisor = remainder;
  }
  printf("The greatest common divisor of 60 and 24 is %d\n", gcd);

  // Calculate the least common multiple of 8 and 12 using prime factorization
  int lcm = 0;
  int factors = 0;
  for (int i = 2; i <= 12; i++) {
    while (8 % i == 0 && 12 % i == 0) {
      factors++;
      lcm *= i;
    }
  }
  printf("The least common multiple of 8 and 12 is %d\n", lcm);

  // Print a creative conclusion about the power of arithmetic
  printf("Arithmetic is a powerful tool that allows us to understand and manipulate the world around us. Whether it's calculating the sum of a series, finding the greatest common divisor of two numbers, or determining the least common multiple of two numbers, arithmetic provides the foundation for countless applications and discoveries.\n");

  // End the program
  return 0;
}