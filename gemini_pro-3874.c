//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a macro to square a number
#define SQR(x) ((x) * (x))

// Define a macro to cube a number
#define CUBE(x) ((x) * (x) * (x))

// Define a function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Define a function to calculate the nth Fibonacci number
int fibonacci(int n) {
  if (n == 0 || n == 1) {
    return 1;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Define a function to calculate the nth Catalan number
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

// Define a function to calculate the nth Bell number
int bell(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += bell(i) * SQR(n - i);
    }
    return sum;
  }
}

// Define a function to calculate the nth Stirling number of the first kind
int stirling1(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += stirling1(i) * SQR(n - i);
    }
    return -sum;
  }
}

// Define a function to calculate the nth Stirling number of the second kind
int stirling2(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += stirling2(i) * SQR(n - i);
    }
    return sum;
  }
}

// Define a function to calculate the nth Eulerian number
int eulerian(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += eulerian(i) * SQR(n - i);
    }
    return sum;
  }
}

// Define a function to calculate the nth Lah number
int lah(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += lah(i) * SQR(n - i);
    }
    return sum;
  }
}

// Define a function to calculate the nth Motzkin number
int motzkin(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += motzkin(i) * SQR(n - i);
    }
    return sum;
  }
}

int main() {
  // Print the first 10 factorial numbers
  printf("The first 10 factorial numbers are:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d! = %d\n", i, factorial(i));
  }

  // Print the first 10 Fibonacci numbers
  printf("\nThe first 10 Fibonacci numbers are:\n");
  for (int i = 0; i < 10; i++) {
    printf("F(%d) = %d\n", i, fibonacci(i));
  }

  // Print the first 10 Catalan numbers
  printf("\nThe first 10 Catalan numbers are:\n");
  for (int i = 0; i < 10; i++) {
    printf("C(%d) = %d\n", i, catalan(i));
  }

  // Print the first 10 Bell numbers
  printf("\nThe first 10 Bell numbers are:\n");
  for (int i = 0; i < 10; i++) {
    printf("B(%d) = %d\n", i, bell(i));
  }

  // Print the first 10 Stirling numbers of the first kind
  printf("\nThe first 10 Stirling numbers of the first kind are:\n");
  for (int i = 0; i < 10; i++) {
    printf("s(1,%d) = %d\n", i, stirling1(i));
  }

  // Print the first 10 Stirling numbers of the second kind
  printf("\nThe first 10 Stirling numbers of the second kind are:\n");
  for (int i = 0; i < 10; i++) {
    printf("s(2,%d) = %d\n", i, stirling2(i));
  }

  // Print the first 10 Eulerian numbers
  printf("\nThe first 10 Eulerian numbers are:\n");
  for (int i = 0; i < 10; i++) {
    printf("A(%d) = %d\n", i, eulerian(i));
  }

  // Print the first 10 Lah numbers
  printf("\nThe first 10 Lah numbers are:\n");
  for (int i = 0; i < 10; i++) {
    printf("L(%d) = %d\n", i, lah(i));
  }

  // Print the first 10 Motzkin numbers
  printf("\nThe first 10 Motzkin numbers are:\n");
  for (int i = 0; i < 10; i++) {
    printf("M(%d) = %d\n", i, motzkin(i));
  }

  return 0;
}