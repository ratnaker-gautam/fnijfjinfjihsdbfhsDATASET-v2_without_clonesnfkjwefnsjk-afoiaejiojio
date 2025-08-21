//LLAMA2-13B DATASET v1.0 Category: Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20

// Function to generate a satisfied sentence
void generate_satisfied_sentence(char *buffer, int size) {
  int i, j, word_count = 0;
  char words[MAX_WORD_LENGTH][20];
  char *word;

  // Generate a random word
  word = words[0];
  for (i = 0; i < MAX_WORD_LENGTH; i++) {
    word[i] = 'a' + (rand() % 26);
  }

  // Add the word to the sentence
  strcat(buffer, word);
  word_count++;

  // Check if the sentence is long enough
  if (word_count >= 5) {
    // Add a random punctuation mark
    char punctuation = '!';
    switch (rand() % 4) {
      case 0:
        punctuation = '!';
        break;
      case 1:
        punctuation = '?';
        break;
      case 2:
        punctuation = '>';
        break;
      case 3:
        punctuation = '+';
        break;
    }
    strcat(buffer, punctuation);

    // Reset the word count
    word_count = 0;
  }

  // Generate another word
  for (j = 1; j < MAX_WORD_LENGTH; j++) {
    word = words[j];
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
      word[i] = 'a' + (rand() % 26);
    }
    strcat(buffer, word);
    word_count++;

    // Check if the sentence is long enough
    if (word_count >= 5) {
      break;
    }
  }
}

int main() {
  char buffer[MAX_SENTENCE_LENGTH];
  generate_satisfied_sentence(buffer, sizeof(buffer));
  printf("%s\n", buffer);
  return 0;
}