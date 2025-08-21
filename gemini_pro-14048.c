//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int p;
  int q;
  int e;
  int d;
  int n;
  int phi_n;
} PublicKey;

PublicKey generate_public_key(int p, int q) {
  PublicKey key;
  key.p = p;
  key.q = q;
  key.n = p * q;
  key.phi_n = (p - 1) * (q - 1);

  int i;
  for (i = 2; i < key.phi_n; i++) {
    if (gcd(i, key.phi_n) == 1) {
      key.e = i;
      break;
    }
  }

  key.d = mod_inverse(key.e, key.phi_n);

  return key;
}

int gcd(int a, int b) {
  if (b == 0) {
    return a;
  }
  return gcd(b, a % b);
}

int mod_inverse(int a, int m) {
  int x, y;
  extended_gcd(a, m, &x, &y);
  return (x % m + m) % m;
}

void extended_gcd(int a, int b, int *x, int *y) {
  if (b == 0) {
    *x = 1;
    *y = 0;
    return;
  }
  int x1, y1;
  extended_gcd(b, a % b, &x1, &y1);
  *x = y1;
  *y = x1 - (a / b) * y1;
}

int encrypt(PublicKey key, int plaintext) {
  return mod_pow(plaintext, key.e, key.n);
}

int decrypt(PublicKey key, int ciphertext) {
  return mod_pow(ciphertext, key.d, key.n);
}

int mod_pow(int base, int exponent, int modulus) {
  int result = 1;
  base = base % modulus;
  while (exponent > 0) {
    if (exponent % 2 == 1) {
      result = (result * base) % modulus;
    }
    base = (base * base) % modulus;
    exponent = exponent >> 1;
  }
  return result;
}

void print_public_key(PublicKey key) {
  printf("Public Key:\n");
  printf("p: %d\n", key.p);
  printf("q: %d\n", key.q);
  printf("n: %d\n", key.n);
  printf("e: %d\n", key.e);
  printf("d: %d\n", key.d);
  printf("phi_n: %d\n", key.phi_n);
}

int main() {
  int p = 7;
  int q = 11;
  PublicKey key = generate_public_key(p, q);
  print_public_key(key);
  int plaintext = 123;
  int ciphertext = encrypt(key, plaintext);
  printf("Ciphertext: %d\n", ciphertext);
  int decrypted_plaintext = decrypt(key, ciphertext);
  printf("Decrypted Plaintext: %d\n", decrypted_plaintext);
  return 0;
}