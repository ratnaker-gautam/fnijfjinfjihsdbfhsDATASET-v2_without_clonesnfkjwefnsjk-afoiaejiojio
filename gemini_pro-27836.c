//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  int p;
  int q;
  int n;
  int e;
  int d;
} rsa_key;

rsa_key generate_rsa_key(int bits) {
  rsa_key key;
  key.p = 0;
  key.q = 0;
  key.n = 0;
  key.e = 0;
  key.d = 0;

  int i, j;
  srand(time(NULL));
  while (key.p == 0 || key.q == 0) {
    key.p = rand() % ((1 << bits) - 1);
    key.q = rand() % ((1 << bits) - 1);
    if (key.p == key.q) {
      key.p = 0;
      key.q = 0;
    }
  }

  key.n = key.p * key.q;
  key.e = 65537;

  for (i = 1; i < key.n; i++) {
    if ((key.e * i) % key.n == 1) {
      key.d = i;
      break;
    }
  }

  return key;
}

int rsa_encrypt(rsa_key key, int message) {
  return (int)pow(message, key.e) % key.n;
}

int rsa_decrypt(rsa_key key, int ciphertext) {
  return (int)pow(ciphertext, key.d) % key.n;
}

int main() {
  rsa_key key = generate_rsa_key(1024);

  int message = 12345;
  int ciphertext = rsa_encrypt(key, message);
  int decrypted_message = rsa_decrypt(key, ciphertext);

  printf("Message: %d\n", message);
  printf("Ciphertext: %d\n", ciphertext);
  printf("Decrypted Message: %d\n", decrypted_message);

  return 0;
}