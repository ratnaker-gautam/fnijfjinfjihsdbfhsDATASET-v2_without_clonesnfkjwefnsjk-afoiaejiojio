//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024

int main() {
  srand(time(NULL));
  char message[MAX_LENGTH];
  int i, j, k;
  for (i = 0; i < MAX_LENGTH; i++) {
    message[i] = ' ';
  }

  // Generate a random word
  char word[10];
  for (i = 0; i < 10; i++) {
    word[i] = 'a' + (rand() % 26);
  }

  // Add the word to the message
  strncat(message, word, strlen(word));

  // Add some random punctuation
  for (i = 0; i < 5; i++) {
    j = rand() % 5;
    switch (j) {
      case 0:
        message[i + strlen(word)] = '.';
        break;
      case 1:
        message[i + strlen(word)] = ',';
        break;
      case 2:
        message[i + strlen(word)] = '!';
        break;
      case 3:
        message[i + strlen(word)] = '@';
        break;
      case 4:
        message[i + strlen(word)] = '#';
        break;
    }
  }

  // Add some random spaces
  for (i = 0; i < 10; i++) {
    message[i + strlen(word)] = ' ';
  }

  // Print the message
  printf("%s\n", message);

  return 0;
}