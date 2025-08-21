//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 50
#define MIN_SENTENCE_LENGTH 10
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3
#define MAX_SYMBOLS 5
#define MIN_SYMBOLS 2

// Function to generate a random sentence
void generate_sentence(char *sentence, int min_len, int max_len, int symbols) {
  int i, j, k;
  char word[MAX_WORD_LENGTH + 1];
  char symbol[MAX_SYMBOLS + 1];

  // Generate a random word
  for (i = 0; i < min_len; i++) {
    word[i] = 'a' + (rand() % 26);
  }
  word[i] = '\0';

  // Generate a random symbol
  for (j = 0; j < symbols; j++) {
    symbol[j] = 'a' + (rand() % 26);
  }
  symbol[j] = '\0';

  // Generate a random sentence
  for (k = 0; k < max_len - min_len; k++) {
    sentence[k] = word[rand() % strlen(word)];
  }
  sentence[k] = '\0';

  // Add a random symbol at the end of the sentence
  sentence[strlen(sentence)] = symbol[rand() % strlen(symbol)];
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH + 1];
  int min_len = MIN_SENTENCE_LENGTH, max_len = MAX_SENTENCE_LENGTH;
  int symbols = MAX_SYMBOLS;

  // Generate a random sentence
  generate_sentence(sentence, min_len, max_len, symbols);

  // Print the generated sentence
  printf("The sentence is: %s\n", sentence);

  return 0;
}