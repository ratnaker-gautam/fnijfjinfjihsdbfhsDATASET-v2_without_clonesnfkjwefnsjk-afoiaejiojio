//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void compress(char *buffer, int bufferSize) {
  int i, j, count = 1, runLength = 1;
  char previousCharacter = buffer[0];

  for (i = 1; i < bufferSize; i++) {
    if (buffer[i] == previousCharacter) {
      runLength++;
    } else {
      previousCharacter = buffer[i];
      compressBlock(buffer, bufferSize, previousCharacter, runLength);
      runLength = 1;
    }
  }

  compressBlock(buffer, bufferSize, previousCharacter, runLength);
}

void compressBlock(char *buffer, int bufferSize, char character, int runLength) {
  int i, j;
  char compressedBuffer[MAX_BUFFER_SIZE];

  for (i = 0; i < runLength; i++) {
    compressedBuffer[i] = character;
  }

  j = 0;
  for (i = 0; i < bufferSize; i++) {
    if (buffer[i] != character) {
      compressedBuffer[j++] = buffer[i];
    }
  }

  memcpy(buffer, compressedBuffer, j);
  bufferSize = j;
}

int main() {
  char buffer[] = "aabbbbcccccaa";
  int bufferSize = sizeof(buffer) / sizeof(char);

  compress(buffer, bufferSize);

  printf("Compressed buffer: ");
  for (int i = 0; i < bufferSize; i++) {
    printf("%c ", buffer[i]);
  }

  printf("\n");

  return 0;
}