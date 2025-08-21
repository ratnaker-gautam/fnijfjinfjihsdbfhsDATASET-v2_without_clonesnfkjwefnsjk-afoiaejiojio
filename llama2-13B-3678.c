//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: modular
// Modular Arithmetic

#include <stdio.h>
#include <stdlib.h>

// Define modular multiplicative inverse
int mod_inv(int a, int n) {
  int x = 0;
  while (n != 0) {
    int t = n;
    n = a * (t % n) + (x *= n);
  }
  return x;
}

// Define modular exponentiation
int mod_pow(int base, int exp, int n) {
  int result = 1;
  while (exp > 0) {
    if (exp & 1) {
      result = (result * base) % n;
    }
    base = (base * base) % n;
    exp >>= 1;
  }
  return result;
}

int main() {
  int a, b, c, d, e, f;

  // Modular multiplication
  a = 123;
  b = 456;
  c = a * b % 1000;
  printf("a * b = %d\n", c);

  // Modular exponentiation
  d = 234;
  e = 567;
  f = mod_pow(d, e, 1000);
  printf("234^567 = %d\n", f);

  // Modular inverse
  a = 789;
  b = mod_inv(a, 1000);
  printf("789^(-1) = %d\n", b);

  return 0;
}