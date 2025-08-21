//LLAMA2-13B DATASET v1.0 Category: Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 1024
#define MAX_WORD_LEN 32

void encode(char *message, int len);
void decode(char *message, int len);

int main() {
  srand(time(NULL));

  char message[] = "The quick brown fox jumps over the lazy dog";
  int len = strlen(message);

  printf("Original message: %s\n", message);

  encode(message, len);
  printf("Encoded message: %s\n", message);

  decode(message, len);
  printf("Decoded message: %s\n", message);

  return 0;
}

void encode(char *message, int len) {
  int i, j, k;
  char encoded[len * 2];

  for (i = 0; i < len; i++) {
    encoded[i * 2] = message[i];
    encoded[i * 2 + 1] = (message[i] > 32) ? (message[i] + 32) : (message[i] - 32);
  }

  printf("Encoded message: %s\n", encoded);
}

void decode(char *message, int len) {
  int i, j;
  char decoded[len];

  for (i = 0; i < len; i++) {
    decoded[i] = message[i * 2] - 32;
    if (message[i * 2 + 1] == 0) {
      break;
    }
    decoded[i] = (decoded[i] * 32) + message[i * 2 + 1];
  }

  printf("Decoded message: %s\n", decoded);
}