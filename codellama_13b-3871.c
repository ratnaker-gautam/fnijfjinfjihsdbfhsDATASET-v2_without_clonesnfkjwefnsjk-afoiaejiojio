//Code Llama-13B DATASET v1.0 Category: Encryption ; Style: shape shifting
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <time.h>

  #define KEY_LENGTH 256
  #define BLOCK_SIZE 16
  #define ENCRYPT 0
  #define DECRYPT 1

  void generate_key(char *key, int length) {
    int i;
    srand(time(NULL));
    for (i = 0; i < length; i++) {
      key[i] = rand() % 256;
    }
  }

  void shift_bytes(char *input, int length, int shift, int mode) {
    int i;
    char *output = (char *)malloc(length);
    if (mode == ENCRYPT) {
      for (i = 0; i < length; i++) {
        output[i] = (input[i] + shift) % 256;
      }
    } else {
      for (i = 0; i < length; i++) {
        output[i] = (input[i] - shift) % 256;
      }
    }
    memcpy(input, output, length);
    free(output);
  }

  int main(int argc, char **argv) {
    char key[KEY_LENGTH];
    generate_key(key, KEY_LENGTH);

    char input[BLOCK_SIZE];
    char output[BLOCK_SIZE];
    int shift = 1;

    while (1) {
      printf("Enter input: ");
      fgets(input, BLOCK_SIZE, stdin);

      shift_bytes(input, BLOCK_SIZE, shift, ENCRYPT);
      printf("Encrypted: %s\n", input);

      shift_bytes(input, BLOCK_SIZE, shift, DECRYPT);
      printf("Decrypted: %s\n", input);
    }

    return 0;
  }