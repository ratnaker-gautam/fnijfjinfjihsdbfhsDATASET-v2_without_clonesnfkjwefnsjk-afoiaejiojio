//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 100

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} WordCount;

void count_words(WordCount *words, int *word_count, char *input) {
  char *token;
  int i, j;

  token = strtok(input, " ,.!?\n");

  while (token != NULL) {
    for (i = 0; i < *word_count; i++) {
      if (strcmp(token, words[i].word) == 0) {
        words[i].count++;
        break;
      }
    }

    if (i == *word_count) {
      strcpy(words[*word_count].word, token);
      words[*word_count].count = 1;
      *word_count += 1;
    }

    token = strtok(NULL, " ,.!?\n");
  }
}

void print_word_count(WordCount *words, int word_count) {
  int i;

  for (i = 0; i < word_count; i++) {
    printf("%s: %d\n", words[i].word, words[i].count);
  }
}

int main() {
  WordCount words[MAX_WORD_COUNT];
  int word_count = 0;
  char input[1024];

  while (fgets(input, 1024, stdin) != NULL) {
    count_words(words, &word_count, input);
  }

  print_word_count(words, word_count);

  return 0;
}