//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  int p;
  int q;
  int n;
  int phi_n;
  int e;
  int d;
} rsa_key;

rsa_key generate_rsa_key(int bits) {
  srand(time(NULL));
  rsa_key key;
  key.p = generate_prime(bits / 2);
  key.q = generate_prime(bits / 2);
  key.n = key.p * key.q;
  key.phi_n = (key.p - 1) * (key.q - 1);
  key.e = generate_coprime(key.phi_n);
  key.d = modinv(key.e, key.phi_n);
  return key;
}

int generate_prime(int bits) {
  int prime = 0;
  while (!is_prime(prime)) {
    prime = rand() % ((1 << bits) - 1) + 1;
  }
  return prime;
}

int is_prime(int num) {
  if (num < 2) return 0;
  if (num % 2 == 0 && num != 2) return 0;
  for (int i = 3; i * i <= num; i += 2) {
    if (num % i == 0) return 0;
  }
  return 1;
}

int generate_coprime(int num) {
  int coprime = 0;
  while (gcd(coprime, num) != 1) {
    coprime = rand() % num + 1;
  }
  return coprime;
}

int gcd(int a, int b) {
  if (b == 0)
    return a;
  return gcd(b, a % b);
}

int modinv(int a, int m) {
  int x, y, gcd;
  extended_gcd(a, m, &x, &y, &gcd);
  if (gcd != 1)
    return -1;
  return (x % m + m) % m;
}

void extended_gcd(int a, int b, int *x, int *y, int *gcd) {
  if (b == 0) {
    *x = 1;
    *y = 0;
    *gcd = a;
    return;
  }
  int x1, y1, gcd1;
  extended_gcd(b, a % b, &x1, &y1, &gcd1);
  *x = y1;
  *y = x1 - (a / b) * y1;
  *gcd = gcd1;
}

int encrypt(int msg, rsa_key key) {
  return modpow(msg, key.e, key.n);
}

int decrypt(int ciphertext, rsa_key key) {
  return modpow(ciphertext, key.d, key.n);
}

int modpow(int base, int exponent, int modulus) {
  int result = 1;
  while (exponent > 0) {
    if (exponent % 2 == 1)
      result = (result * base) % modulus;
    base = (base * base) % modulus;
    exponent /= 2;
  }
  return result;
}

int main() {
  rsa_key key = generate_rsa_key(1024);
  int msg = 12345;
  int ciphertext = encrypt(msg, key);
  int decrypted_msg = decrypt(ciphertext, key);
  printf("Message: %d\n", msg);
  printf("Encrypted: %d\n", ciphertext);
  printf("Decrypted: %d\n", decrypted_msg);
  return 0;
}