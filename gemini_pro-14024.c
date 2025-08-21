//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BITS 256

int gcd(int a, int b) {
  if (b == 0) return a;
  return gcd(b, a % b);
}

int multiplicative_inverse(int e, int phi_n) {
  for (int i = 1; i < phi_n; i++) {
    if ((e * i) % phi_n == 1) return i;
  }
  return -1;
}

void generate_keys(int *p, int *q, int *e, int *n, int *phi_n, int *d) {
  *p = 23; *q = 17;
  *n = *p * *q;
  *phi_n = (*p - 1) * (*q - 1);
  do {
    *e = rand() % *phi_n;
  } while (gcd(*e, *phi_n) != 1);
  *d = multiplicative_inverse(*e, *phi_n);
}

int encrypt(int m, int e, int n) {
  return (int) pow(m, e) % n;
}

int decrypt(int c, int d, int n) {
  return (int) pow(c, d) % n;
}

int main() {
  srand(time(NULL));
  int p, q, e, n, phi_n, d, m, c;

  printf("*** RSA Public-Key Encryption Extravaganza ***\n");
  generate_keys(&p, &q, &e, &n, &phi_n, &d);
  printf("\nPublic Key:\n");
  printf("\t Modulus (n): %d\n", n);
  printf("\t Public Exponent (e): %d\n", e);
  printf("\nPrivate Key:\n");
  printf("\t Private Exponent (d): %d\n", d);

  printf("\n*** Encryption ***\n");
  printf("Enter a message (positive integer): ");
  scanf("%d", &m);
  c = encrypt(m, e, n);
  printf("Encrypted Message: %d\n", c);

  printf("\n*** Decryption ***\n");
  m = decrypt(c, d, n);
  printf("Decrypted Message: %d\n", m);

  printf("\n*** Success! ***\n");
  return 0;
}