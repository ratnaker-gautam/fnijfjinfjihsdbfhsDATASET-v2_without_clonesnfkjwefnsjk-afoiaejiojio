//LLAMA2-13B DATASET v1.0 Category: Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 100
#define MAGIC_WORD "MAGICAL_WORLD"

int main() {
  // Initialize magic wand
  char magic_wand[50];
  srand(time(NULL));
  for (int i = 0; i < 50; i++) {
    magic_wand[i] = 'a' + (rand() % 26);
  }

  // Read input sentence
  char sentence[MAX_SENTENCE_LENGTH];
  printf("Enter a sentence to be magified:\n");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Check for magic word
  if (strstr(sentence, MAGIC_WORD) != NULL) {
    printf("You found the magic word! Your sentence is now magical.\n");
    // Perform magic on sentence
    for (int i = 0; i < strlen(sentence); i++) {
      switch (rand() % 4) {
        case 0:
          sentence[i] = sentence[i] + 1;
          break;
        case 1:
          sentence[i] = sentence[i] - 1;
          break;
        case 2:
          sentence[i] = sentence[i] * 2;
          break;
        case 3:
          sentence[i] = sentence[i] / 2;
          break;
      }
    }
  } else {
    printf("No magic word found. Try again!\n");
  }

  // Print magified sentence
  printf("Here is your magified sentence:\n");
  printf("%s\n", sentence);

  return 0;
}