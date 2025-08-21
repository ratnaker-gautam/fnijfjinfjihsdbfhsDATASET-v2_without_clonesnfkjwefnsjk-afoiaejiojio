//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the factorial of a number
int factorial(int n) {
  // Base case: factorial of 0 is 1
  if (n == 0) {
    return 1;
  }
  // Recursive case: factorial of n is n times the factorial of n-1
  else {
    return n * factorial(n - 1);
  }
}

// Function to print the Fibonacci sequence
void fibonacci(int n) {
  // Base case: first two terms of the sequence are 0 and 1
  if (n == 0) {
    printf("0 ");
  }
  else if (n == 1) {
    printf("1 ");
  }
  // Recursive case: each subsequent term is the sum of the previous two terms
  else {
    fibonacci(n - 1);
    fibonacci(n - 2);
  }
}

// Function to check if a number is prime
int is_prime(int n) {
  // Base case: 1 is not prime
  if (n == 1) {
    return 0;
  }
  // Recursive case: check if n is divisible by any number from 2 to n-1
  else {
    for (int i = 2; i < n; i++) {
      if (n % i == 0) {
        return 0;
      }
    }
    return 1;
  }
}

// Function to find the greatest common divisor of two numbers
int gcd(int a, int b) {
  // Base case: gcd of a number and 0 is the number itself
  if (b == 0) {
    return a;
  }
  // Recursive case: gcd of two numbers is the gcd of the second number and the remainder of the first number divided by the second number
  else {
    return gcd(b, a % b);
  }
}

// Function to print the lyrics of the song "99 Bottles of Beer"
void bottles_of_beer(int n) {
  // Base case: no more bottles of beer
  if (n == 0) {
    printf("No more bottles of beer on the wall, no more bottles of beer.\n");
    printf("Go to the store and buy some more, 99 bottles of beer on the wall.\n");
  }
  // Recursive case: print the lyrics for n bottles of beer
  else {
    printf("%d bottles of beer on the wall, %d bottles of beer.\n", n, n);
    printf("Take one down and pass it around, %d bottles of beer on the wall.\n", n - 1);
    bottles_of_beer(n - 1);
  }
}

int main() {
  // Get the user's choice of function to run
  int choice;
  printf("Enter your choice of function to run:\n");
  printf("1. Calculate the factorial of a number\n");
  printf("2. Print the Fibonacci sequence\n");
  printf("3. Check if a number is prime\n");
  printf("4. Find the greatest common divisor of two numbers\n");
  printf("5. Print the lyrics of the song \"99 Bottles of Beer\"\n");
  scanf("%d", &choice);

  // Call the chosen function
  switch (choice) {
  case 1:
    int n;
    printf("Enter a number to calculate the factorial of: ");
    scanf("%d", &n);
    printf("The factorial of %d is %d.\n", n, factorial(n));
    break;
  case 2:
    int num_terms;
    printf("Enter the number of terms to print in the Fibonacci sequence: ");
    scanf("%d", &num_terms);
    printf("The first %d terms of the Fibonacci sequence are: ", num_terms);
    fibonacci(num_terms - 1);
    printf("\n");
    break;
  case 3:
    int num;
    printf("Enter a number to check if it is prime: ");
    scanf("%d", &num);
    if (is_prime(num)) {
      printf("%d is a prime number.\n", num);
    }
    else {
      printf("%d is not a prime number.\n", num);
    }
    break;
  case 4:
    int a, b;
    printf("Enter two numbers to find the greatest common divisor of: ");
    scanf("%d %d", &a, &b);
    printf("The greatest common divisor of %d and %d is %d.\n", a, b, gcd(a, b));
    break;
  case 5:
    int num_bottles;
    printf("Enter the number of bottles of beer to start with: ");
    scanf("%d", &num_bottles);
    bottles_of_beer(num_bottles);
    break;
  default:
    printf("Invalid choice. Please enter a number between 1 and 5.\n");
  }

  return 0;
}