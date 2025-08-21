//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 1000

void word_count(char *text) {
  char *word = strtok(text, " ");
  int i = 0;
  while (word != NULL) {
    if (i >= MAX_WORD_LENGTH) {
      printf("Word %s is too long (%d characters)\n", word, strlen(word));
      break;
    }
    i++;
    word = strtok(NULL, " ");
  }
  if (i == 0) {
    printf("No words found in input text\n");
  }
}

int main() {
  srand(time(NULL));
  char text[MAX_LINES];
  int words = 0;
  int longest_word = 0;

  // Generate some random text
  for (int i = 0; i < MAX_LINES; i++) {
    text[i] = 'a' + (rand() % 26);
  }

  word_count(text);

  // Find the longest word
  for (int i = 0; i < MAX_WORD_LENGTH; i++) {
    longest_word = strcspn(text, " ");
    if (longest_word > longest_word) {
      longest_word = 0;
    }
  }

  printf("Longest word: %s (%d characters)\n", text, longest_word);

  return 0;
}