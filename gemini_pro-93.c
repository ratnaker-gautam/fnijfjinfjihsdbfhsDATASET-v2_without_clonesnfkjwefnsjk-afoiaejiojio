//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// A recursive function to print the reverse of a string
void reverseString(char *str) {
  if (*str) {
    reverseString(str + 1);
    putchar(*str);
  }
}

// A recursive function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// A recursive function to calculate the sum of the digits of a number
int sumOfDigits(int n) {
  if (n == 0) {
    return 0;
  } else {
    return n % 10 + sumOfDigits(n / 10);
  }
}

// A recursive function to check if a number is prime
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

// A recursive function to find the greatest common divisor of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// A recursive function to generate all the permutations of a string
void permute(char *str, int l, int r) {
  if (l == r) {
    printf("%s\n", str);
  } else {
    for (int i = l; i <= r; i++) {
      swap(str, l, i);
      permute(str, l + 1, r);
      swap(str, l, i);
    }
  }
}

// A recursive function to swap two characters in a string
void swap(char *str, int i, int j) {
  char temp = str[i];
  str[i] = str[j];
  str[j] = temp;
}

// A recursive function to generate all the combinations of a string
void combine(char *str, int l, int r) {
  if (l == r) {
    printf("%s\n", str);
  } else {
    for (int i = l; i <= r; i++) {
      swap(str, l, i);
      combine(str, l + 1, r);
      swap(str, l, i);
      combine(str, l + 1, r);
    }
  }
}

// A recursive function to generate all the subsets of a string
void subset(char *str, int l, int r) {
  if (l == r) {
    printf("%s\n", str);
  } else {
    for (int i = l; i <= r; i++) {
      swap(str, l, i);
      subset(str, l + 1, r);
      swap(str, l, i);
      subset(str, l + 1, r);
    }
  }
}

int main() {
  char str[] = "hello";
  reverseString(str);
  printf("\n");
  printf("%d\n", factorial(5));
  printf("%d\n", sumOfDigits(12345));
  printf("%d\n", isPrime(13));
  printf("%d\n", gcd(12, 18));
  permute(str, 0, strlen(str) - 1);
  combine(str, 0, strlen(str) - 1);
  subset(str, 0, strlen(str) - 1);
  return 0;
}