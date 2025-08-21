//GEMINI-pro DATASET v1.0 Category: Educational ; Style: recursive
#include <stdio.h>

// Function to calculate the factorial of a given number
int factorial(int n) {
  // Base case: if n is 0 or 1, return 1
  if (n == 0 || n == 1) {
    return 1;
  }

  // Recursive case: otherwise, return n * factorial(n - 1)
  else {
    return n * factorial(n - 1);
  }
}

// Function to calculate the sum of the first n natural numbers
int sum_of_natural_numbers(int n) {
  // Base case: if n is 0, return 0
  if (n == 0) {
    return 0;
  }

  // Recursive case: otherwise, return n + sum_of_natural_numbers(n - 1)
  else {
    return n + sum_of_natural_numbers(n - 1);
  }
}

// Function to calculate the greatest common divisor (GCD) of two numbers
int gcd(int a, int b) {
  // Base case: if b is 0, return a
  if (b == 0) {
    return a;
  }

  // Recursive case: otherwise, return the GCD of b and the remainder of a divided by b
  else {
    return gcd(b, a % b);
  }
}

// Function to calculate the Fibonacci sequence
int fibonacci(int n) {
  // Base case: if n is 0 or 1, return 1
  if (n == 0 || n == 1) {
    return 1;
  }

  // Recursive case: otherwise, return fibonacci(n - 1) + fibonacci(n - 2)
  else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Function to calculate the binomial coefficient
int binomial_coefficient(int n, int k) {
  // Base case: if k is 0 or n, return 1
  if (k == 0 || k == n) {
    return 1;
  }

  // Recursive case: otherwise, return binomial_coefficient(n - 1, k - 1) + binomial_coefficient(n - 1, k)
  else {
    return binomial_coefficient(n - 1, k - 1) + binomial_coefficient(n - 1, k);
  }
}

// Function to calculate the Ackermann function
int ackermann(int m, int n) {
  // Base case: if m is 0, return n + 1
  if (m == 0) {
    return n + 1;
  }

  // Base case: if n is 0, return ackermann(m - 1, 1)
  else if (n == 0) {
    return ackermann(m - 1, 1);
  }

  // Recursive case: otherwise, return ackermann(m - 1, ackermann(m, n - 1))
  else {
    return ackermann(m - 1, ackermann(m, n - 1));
  }
}

// Function to calculate the Tower of Hanoi
int tower_of_hanoi(int n, char from, char to, char aux) {
  // Base case: if n is 1, move the disk from the 'from' rod to the 'to' rod
  if (n == 1) {
    printf("Move disk 1 from rod %c to rod %c\n", from, to);
    return 1;
  }

  // Recursive case: otherwise, move n - 1 disks from the 'from' rod to the 'aux' rod, then move the remaining disk from the 'from' rod to the 'to' rod, then move the n - 1 disks from the 'aux' rod to the 'to' rod
  else {
    tower_of_hanoi(n - 1, from, aux, to);
    printf("Move disk %d from rod %c to rod %c\n", n, from, to);
    tower_of_hanoi(n - 1, aux, to, from);
    return 1;
  }
}

int main() {
  // Print the factorial of 5
  printf("Factorial of 5: %d\n", factorial(5));

  // Print the sum of the first 10 natural numbers
  printf("Sum of the first 10 natural numbers: %d\n", sum_of_natural_numbers(10));

  // Print the GCD of 12 and 18
  printf("GCD of 12 and 18: %d\n", gcd(12, 18));

  // Print the 10th Fibonacci number
  printf("10th Fibonacci number: %d\n", fibonacci(10));

  // Print the binomial coefficient of 10 choose 5
  printf("Binomial coefficient of 10 choose 5: %d\n", binomial_coefficient(10, 5));

  // Print the Ackermann function of 3, 2
  printf("Ackermann function of 3, 2: %d\n", ackermann(3, 2));

  // Print the Tower of Hanoi for 3 disks
  tower_of_hanoi(3, 'A', 'C', 'B');

  return 0;
}