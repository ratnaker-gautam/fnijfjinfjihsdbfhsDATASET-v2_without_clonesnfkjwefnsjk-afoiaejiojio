//Gemma-7B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MOD 2147483647

long powmod(long a, long b, long n) {
  long r = 1, i;
  for (i = 0; i < b; i++) {
    r = (r * a) % n;
  }
  return r;
}

long gcd(long a, long b) {
  if (b) {
    return gcd(b, a % b);
  } else {
    return a;
  }
}

long prime(long n) {
  if (n <= 1) {
    return 0;
  } else if (n <= 3) {
    return 1;
  } else if (n % 2 == 0) {
    return 0;
  } else if (n % 3 == 0) {
    return 0;
  } else {
    for (long i = 5; i * i <= n; i += 6) {
      if (n % i == 0) {
        return 0;
      }
    }
    return 1;
  }
}

int main() {
  long e, d, n, msg, enc, dec;

  n = prime(11);
  e = powmod(3, n - 1, n);
  d = gcd(e, n);

  msg = 12;
  enc = powmod(e, msg, n);
  dec = powmod(d, enc, n);

  printf("n = %ld\ne = %ld\nd = %ld\n", n, e, d);
  printf("msg = %ld\nenc = %ld\ndec = %ld\n", msg, enc, dec);

  return 0;
}