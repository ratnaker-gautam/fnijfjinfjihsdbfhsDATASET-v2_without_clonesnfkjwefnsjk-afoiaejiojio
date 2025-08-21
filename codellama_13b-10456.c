//Code Llama-13B DATASET v1.0 Category: Alien Language Translator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 80

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} Word;

void print_word(Word word) {
  printf("%s ", word.word);
}

void print_sentence(Word sentence[MAX_SENTENCE_LENGTH]) {
  int i;
  for (i = 0; i < MAX_SENTENCE_LENGTH; i++) {
    if (sentence[i].count > 0) {
      print_word(sentence[i]);
    }
  }
  printf("\n");
}

int main() {
  Word sentence[MAX_SENTENCE_LENGTH];
  int i, j;
  char word[MAX_WORD_LENGTH];

  // Initialize the sentence array
  for (i = 0; i < MAX_SENTENCE_LENGTH; i++) {
    sentence[i].count = 0;
  }

  // Read input from the user
  while (scanf("%s", word) != EOF) {
    // Check if the word is already in the sentence
    for (i = 0; i < MAX_SENTENCE_LENGTH; i++) {
      if (strcmp(sentence[i].word, word) == 0) {
        // Increment the count if the word is already in the sentence
        sentence[i].count++;
        break;
      }
    }

    // If the word is not already in the sentence, add it to the sentence
    if (i == MAX_SENTENCE_LENGTH) {
      for (j = 0; j < MAX_SENTENCE_LENGTH; j++) {
        if (sentence[j].count == 0) {
          strcpy(sentence[j].word, word);
          sentence[j].count = 1;
          break;
        }
      }
    }
  }

  // Print the translated sentence
  print_sentence(sentence);

  return 0;
}