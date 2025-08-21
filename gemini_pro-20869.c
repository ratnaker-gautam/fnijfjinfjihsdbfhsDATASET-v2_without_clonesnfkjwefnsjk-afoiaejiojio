//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  int p;
  int q;
  int n;
  int phi_n;
  int e;
  int d;
} RSA_PublicKey;

RSA_PublicKey generate_rsa_public_key() {
  RSA_PublicKey key;

  // Generate prime numbers p and q
  key.p = rand() % 1000 + 100;
  key.q = rand() % 1000 + 100;

  // Calculate n
  key.n = key.p * key.q;

  // Calculate phi(n)
  key.phi_n = (key.p - 1) * (key.q - 1);

  // Choose e such that gcd(e, phi(n)) = 1
  key.e = 3;
  while (gcd(key.e, key.phi_n) != 1) {
    key.e++;
  }

  // Calculate d such that d * e = 1 (mod phi(n))
  key.d = modinv(key.e, key.phi_n);

  return key;
}

int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

int modinv(int a, int m) {
  int x, y, u, v, gcd;

  u = a;
  v = m;
  x = 0;
  y = 1;

  while (v != 0) {
    gcd = u / v;
    u = u % v;
    x = x - gcd * y;
    y = y - gcd * x;
  }

  while (x < 0) {
    x = x + m;
  }

  return x;
}

int main() {
  RSA_PublicKey key = generate_rsa_public_key();

  // Print the public key
  printf("Public key:\n");
  printf("p: %d\n", key.p);
  printf("q: %d\n", key.q);
  printf("n: %d\n", key.n);
  printf("e: %d\n", key.e);

  return 0;
}