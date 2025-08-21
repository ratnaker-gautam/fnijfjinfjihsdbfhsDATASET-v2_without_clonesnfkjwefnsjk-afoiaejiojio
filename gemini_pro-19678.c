//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Function to calculate the sum of the digits of a number
int sumOfDigits(int n) {
  if (n == 0) {
    return 0;
  } else {
    return (n % 10) + sumOfDigits(n / 10);
  }
}

// Function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// Function to calculate the number of digits in a number
int numberOfDigits(int n) {
  if (n == 0) {
    return 0;
  } else {
    return 1 + numberOfDigits(n / 10);
  }
}

// Function to reverse a number
int reverseNumber(int n) {
  if (n == 0) {
    return 0;
  } else {
    return (n % 10) * pow(10, numberOfDigits(n) - 1) + reverseNumber(n / 10);
  }
}

// Function to check if a number is prime
int isPrime(int n) {
  if (n <= 1) {
    return 0;
  } else if (n <= 3) {
    return 1;
  } else if (n % 2 == 0 || n % 3 == 0) {
    return 0;
  } else {
    int i = 5;
    while (i * i <= n) {
      if (n % i == 0 || n % (i + 2) == 0) {
        return 0;
      }
      i += 6;
    }
    return 1;
  }
}

// Function to find the nth Fibonacci number
int fibonacci(int n) {
  if (n == 0) {
    return 0;
  } else if (n == 1) {
    return 1;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Function to find the nth Catalan number
int catalan(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += catalan(i) * catalan(n - i - 1);
    }
    return sum;
  }
}

// Function to find the nth Bell number
int bell(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += bell(i) * stirling(n, i);
    }
    return sum;
  }
}

// Function to find the nth Stirling number of the second kind
int stirling(int n, int k) {
  if (k == 0 || k == n) {
    return 1;
  } else {
    return k * stirling(n - 1, k) + stirling(n - 1, k - 1);
  }
}

int main() {
  // Print the factorial of 5
  printf("Factorial of 5: %d\n", factorial(5));

  // Print the sum of the digits of 12345
  printf("Sum of the digits of 12345: %d\n", sumOfDigits(12345));

  // Print the greatest common divisor of 12 and 18
  printf("Greatest common divisor of 12 and 18: %d\n", gcd(12, 18));

  // Print the number of digits in 12345
  printf("Number of digits in 12345: %d\n", numberOfDigits(12345));

  // Print the reverse of 12345
  printf("Reverse of 12345: %d\n", reverseNumber(12345));

  // Print if 17 is prime
  printf("Is 17 prime? %d\n", isPrime(17));

  // Print the 5th Fibonacci number
  printf("5th Fibonacci number: %d\n", fibonacci(5));

  // Print the 4th Catalan number
  printf("4th Catalan number: %d\n", catalan(4));

  // Print the 3rd Bell number
  printf("3rd Bell number: %d\n", bell(3));

  // Print the Stirling number of the second kind S(5, 2)
  printf("Stirling number of the second kind S(5, 2): %d\n", stirling(5, 2));

  return 0;
}