//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Define the factorial function
int factorial(int n) {
  // Base case: factorial of 0 is 1
  if (n == 0) {
    return 1;
  }
  // Recursive case: factorial of n is n times factorial of n-1
  else {
    return n * factorial(n-1);
  }
}

// Define the Fibonacci function
int fibonacci(int n) {
  // Base cases: Fibonacci of 0 is 0, Fibonacci of 1 is 1
  if (n == 0) {
    return 0;
  }
  if (n == 1) {
    return 1;
  }
  // Recursive case: Fibonacci of n is the sum of Fibonacci of n-1 and Fibonacci of n-2
  else {
    return fibonacci(n-1) + fibonacci(n-2);
  }
}

// Define the Ackermann function
int ackermann(int m, int n) {
  // Base case: Ackermann of 0, n is n+1
  if (m == 0) {
    return n+1;
  }
  // Base case: Ackermann of m, 0 is Ackermann of m-1, 1
  if (n == 0) {
    return ackermann(m-1, 1);
  }
  // Recursive case: Ackermann of m, n is Ackermann of m-1, Ackermann of m, n-1
  else {
    return ackermann(m-1, ackermann(m, n-1));
  }
}

// Define the Tower of Hanoi function
void tower_of_hanoi(int n, char from, char to, char aux) {
  // Base case: no disks to move
  if (n == 0) {
    return;
  }
  // Recursive case: move n-1 disks from "from" to "aux" using "to" as the auxiliary tower
  tower_of_hanoi(n-1, from, aux, to);
  // Move the last disk from "from" to "to"
  printf("Move disk %d from %c to %c\n", n, from, to);
  // Recursive case: move n-1 disks from "aux" to "to" using "from" as the auxiliary tower
  tower_of_hanoi(n-1, aux, to, from);
}

// Define the main function
int main() {
  // Print the factorial of 5
  printf("Factorial of 5: %d\n", factorial(5));

  // Print the Fibonacci of 10
  printf("Fibonacci of 10: %d\n", fibonacci(10));

  // Print the Ackermann of 3, 4
  printf("Ackermann of 3, 4: %d\n", ackermann(3, 4));

  // Print the Tower of Hanoi with 4 disks
  tower_of_hanoi(4, 'A', 'C', 'B');

  return 0;
}