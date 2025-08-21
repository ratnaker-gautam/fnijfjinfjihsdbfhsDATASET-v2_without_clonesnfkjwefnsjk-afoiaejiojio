//Gemma-7B DATASET v1.0 Category: Encryption ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
  int fd, nread, nwritten, key, plaintext, ciphertext;
  char buf[1024], keystr[256], plaintextstr[1024], ciphertextstr[1024];

  system("/bin/clear");
  printf("Welcome to the C Encryption Terminal.\n");
  printf("Please select an option:\n");
  printf("1. Encrypt\n");
  printf("2. Decrypt\n");

  scanf("%d", &key);

  switch (key) {
    case 1:
      printf("Enter the plaintext message: ");
      scanf("%s", plaintextstr);

      printf("Enter the key (a string of characters): ");
      scanf("%s", keystr);

      nread = read(0, buf, 1024);
      nwritten = write(1, buf, nread);

      encrypt(plaintextstr, keystr, ciphertextstr);

      printf("Your ciphertext is: %s\n", ciphertextstr);
      break;
    case 2:
      printf("Enter the ciphertext message: ");
      scanf("%s", ciphertextstr);

      printf("Enter the key (a string of characters): ");
      scanf("%s", keystr);

      decrypt(ciphertextstr, keystr, plaintextstr);

      printf("Your plaintext is: %s\n", plaintextstr);
      break;
  }

  return 0;
}

void encrypt(char *plaintext, char *key, char *ciphertext) {
  int i, keylen, plaintextlen, ciphertextlen;
  keylen = strlen(key);
  plaintextlen = strlen(plaintext);
  ciphertextlen = plaintextlen + keylen;
  ciphertext = (char *)malloc(ciphertextlen);

  for (i = 0; i < plaintextlen; i++) {
    ciphertext[i] = (plaintext[i] - 97) ^ key[i % keylen];
  }

  ciphertext[plaintextlen] = '\0';
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
  int i, keylen, ciphertextlen, plaintextlen;
  keylen = strlen(key);
  ciphertextlen = strlen(ciphertext);
  plaintext = (char *)malloc(ciphertextlen);

  for (i = 0; i < ciphertextlen; i++) {
    plaintext[i] = (ciphertext[i] ^ key[i % keylen]) + 97;
  }

  plaintext[ciphertextlen - 1] = '\0';
}