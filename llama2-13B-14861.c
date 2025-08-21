//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: curious
#include <stdio.h>
#include <string.h>
#include <time.h>

#define KEY "thisisakey"

void encrypt(char *message) {
  int i, j, k;
  char c, d, e;
  char encrypted[256];

  srand(time(NULL));

  for (i = 0; i < strlen(message); i++) {
    c = message[i];

    // Shuffle the letters
    j = rand() % strlen(KEY);
    k = rand() % strlen(KEY);
    d = KEY[j];
    e = KEY[k];

    // Encrypt the letter
    if (c == 'a') {
      if (d == 'a') {
        encrypted[i] = 'e';
      } else if (d == 'e') {
        encrypted[i] = 'a';
      } else {
        encrypted[i] = d;
      }
    } else if (c == 'e') {
      if (d == 'e') {
        encrypted[i] = 'a';
      } else {
        encrypted[i] = d;
      }
    } else {
      encrypted[i] = c;
    }

    // Swap the letters again
    j = rand() % strlen(KEY);
    k = rand() % strlen(KEY);
    d = KEY[j];
    e = KEY[k];

    // Encrypt the letter again
    if (c == 'a') {
      if (d == 'a') {
        encrypted[i] = 'e';
      } else if (d == 'e') {
        encrypted[i] = 'a';
      } else {
        encrypted[i] = d;
      }
    } else if (c == 'e') {
      if (d == 'e') {
        encrypted[i] = 'a';
      } else {
        encrypted[i] = d;
      }
    } else {
      encrypted[i] = c;
    }
  }

  printf("Encrypted message: %s\n", encrypted);
}

int main() {
  char message[] = "Hello, world!";

  encrypt(message);

  return 0;
}