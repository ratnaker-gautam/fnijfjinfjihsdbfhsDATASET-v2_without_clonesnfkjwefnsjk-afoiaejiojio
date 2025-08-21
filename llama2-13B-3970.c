//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: systematic
#include <stdio.h>
#include <string.h>

#define KEY 3

void encrypt(char *str) {
  int i, j, k;
  char c;

  for (i = 0; str[i] != '\0'; i++) {
    c = str[i];

    // Substitute each character with the corresponding cipher character
    if (c >= 'a' && c <= 'z') {
      c = (c - 'a') + KEY;
    } else if (c >= 'A' && c <= 'Z') {
      c = (c - 'A') + KEY;
    }

    str[i] = c;
  }
}

void decrypt(char *str) {
  int i, j, k;
  char c;

  for (i = 0; str[i] != '\0'; i++) {
    c = str[i];

    // Substitute each character with the original character
    if (c >= 'A' && c <= 'Z') {
      c = (c - KEY) + 'A';
    } else if (c >= 'a' && c <= 'z') {
      c = (c - KEY) + 'a';
    }

    str[i] = c;
  }
}

int main() {
  char str[] = "Hello World!";

  // Encrypt the string
  encrypt(str);

  // Print the encrypted string
  printf("Encrypted string: %s\n", str);

  // Decrypt the string
  decrypt(str);

  // Print the decrypted string
  printf("Decrypted string: %s\n", str);

  return 0;
}