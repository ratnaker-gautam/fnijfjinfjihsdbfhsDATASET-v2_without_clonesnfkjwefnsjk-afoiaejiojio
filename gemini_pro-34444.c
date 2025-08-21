//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: innovative
#include <stdio.h>

// The following function prints the Fibonacci sequence up to the nth term.
void fibonacci(int n) {
  if (n <= 1) {
    printf("%d ", n);
  } else {
    fibonacci(n - 1);
    fibonacci(n - 2);
    printf("%d ", n);
  }
}

// The following function prints the factorial of a given number.
int factorial(int n) {
  if (n <= 1) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// The following function prints the sum of the digits of a given number.
int sum_of_digits(int n) {
  if (n == 0) {
    return 0;
  } else {
    return n % 10 + sum_of_digits(n / 10);
  }
}

// The following function prints the reverse of a given string.
void reverse_string(char *str) {
  if (*str == '\0') {
    return;
  } else {
    reverse_string(str + 1);
    printf("%c", *str);
  }
}

int main() {
  // Print the Fibonacci sequence up to the 10th term.
  printf("Fibonacci sequence up to the 10th term: ");
  fibonacci(10);
  printf("\n");

  // Print the factorial of 5.
  printf("Factorial of 5: %d\n", factorial(5));

  // Print the sum of the digits of 12345.
  printf("Sum of the digits of 12345: %d\n", sum_of_digits(12345));

  // Print the reverse of the string "Hello".
  printf("Reverse of the string \"Hello\": ");
  reverse_string("Hello");
  printf("\n");

  return 0;
}