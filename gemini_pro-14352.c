//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define KEY_SIZE 1024

typedef struct {
  unsigned char p[KEY_SIZE];
  unsigned char q[KEY_SIZE];
  unsigned char n[KEY_SIZE];
  unsigned char e[KEY_SIZE];
  unsigned char d[KEY_SIZE];
} rsa_key;

void generate_prime(unsigned char *p, int size) {
  int i, j;
  srand(time(NULL));
  for (i = 0; i < size; i++) {
    p[i] = rand() % 256;
  }
  p[0] |= 1;
  p[size - 1] |= 128;
  for (i = 0; i < size; i++) {
    for (j = 2; j < p[i]; j++) {
      if (p[i] % j == 0) {
        p[i]++;
        break;
      }
    }
  }
}

void gcd(unsigned char *a, unsigned char *b, unsigned char *result) {
  unsigned char t[KEY_SIZE];
  while (memcmp(b, "\0", KEY_SIZE) != 0) {
    memcpy(t, b, KEY_SIZE);
    memcpy(b, a, KEY_SIZE);
    memcpy(a, t, KEY_SIZE);
    for (int i = 0; i < KEY_SIZE; i++) {
      b[i] -= a[i];
    }
  }
  memcpy(result, a, KEY_SIZE);
}

void generate_key(rsa_key *key) {
  generate_prime(key->p, KEY_SIZE);
  generate_prime(key->q, KEY_SIZE);
  memcpy(key->n, key->p, KEY_SIZE);
  for (int i = 0; i < KEY_SIZE; i++) {
    key->n[i] *= key->q[i];
  }
  unsigned char phi_n[KEY_SIZE];
  memcpy(phi_n, key->p, KEY_SIZE);
  for (int i = 0; i < KEY_SIZE; i++) {
    phi_n[i] -= 1;
  }
  unsigned char gcd_result[KEY_SIZE];
  memcpy(gcd_result, key->q, KEY_SIZE);
  for (int i = 0; i < KEY_SIZE; i++) {
    gcd_result[i] -= 1;
  }
  gcd(phi_n, gcd_result, phi_n);
  for (int i = 0; i < KEY_SIZE; i++) {
    if (phi_n[i] == 0) {
      phi_n[i] = 1;
    }
  }
  memcpy(key->e, "\x01\x00\x01", 3);
  for (int i = 3; i < KEY_SIZE; i++) {
    key->e[i] = 0;
  }
  gcd(key->e, phi_n, gcd_result);
  while (memcmp(gcd_result, "\x01", 1) != 0) {
    for (int i = 0; i < KEY_SIZE; i++) {
      key->e[i]++;
    }
    gcd(key->e, phi_n, gcd_result);
  }
  memcpy(key->d, key->e, KEY_SIZE);
  for (int i = 0; i < KEY_SIZE; i++) {
    key->d[i] = -key->d[i];
  }
  for (int i = 0; i < KEY_SIZE; i++) {
    key->d[i] %= phi_n[i];
    if (key->d[i] < 0) {
      key->d[i] += phi_n[i];
    }
  }
}

void encrypt(unsigned char *plaintext, unsigned char *ciphertext, rsa_key *key) {
  unsigned char m[KEY_SIZE];
  memcpy(m, plaintext, KEY_SIZE);
  for (int i = 0; i < KEY_SIZE; i++) {
    for (int j = 0; j < KEY_SIZE; j++) {
      ciphertext[i] += m[j] * key->e[i] * key->n[j];
    }
    ciphertext[i] %= key->n[i];
  }
}

void decrypt(unsigned char *ciphertext, unsigned char *plaintext, rsa_key *key) {
  unsigned char c[KEY_SIZE];
  memcpy(c, ciphertext, KEY_SIZE);
  for (int i = 0; i < KEY_SIZE; i++) {
    for (int j = 0; j < KEY_SIZE; j++) {
      plaintext[i] += c[j] * key->d[i] * key->n[j];
    }
    plaintext[i] %= key->n[i];
  }
}

int main() {
  rsa_key key;
  generate_key(&key);
  unsigned char plaintext[] = "Hello, World!";
  unsigned char ciphertext[KEY_SIZE];
  encrypt(plaintext, ciphertext, &key);
  unsigned char decryptedtext[KEY_SIZE];
  decrypt(ciphertext, decryptedtext, &key);
  printf("%s\n", decryptedtext);
  return 0;
}