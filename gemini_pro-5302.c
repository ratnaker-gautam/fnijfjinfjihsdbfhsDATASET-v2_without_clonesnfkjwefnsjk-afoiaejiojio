//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct word {
  char *str;
  int count;
} word;

int compare_words(const void *a, const void *b) {
  const word *a1 = (const word *)a;
  const word *b1 = (const word *)b;
  return strcmp(a1->str, b1->str);
}

void count_words(const char *text, word *words, int *n_words) {
  char *word_start = NULL;
  int word_length = 0;

  for (int i = 0; i < strlen(text); i++) {
    if (isalpha(text[i])) {
      if (word_start == NULL) {
        word_start = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
        strcpy(word_start, "");
        word_length = 0;
      }
      word_start[word_length++] = tolower(text[i]);
    } else {
      if (word_start != NULL) {
        word_start[word_length] = '\0';
        int found = 0;
        for (int j = 0; j < *n_words; j++) {
          if (strcmp(word_start, words[j].str) == 0) {
            words[j].count++;
            found = 1;
            break;
          }
        }
        if (!found) {
          words[*n_words].str = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
          strcpy(words[*n_words].str, word_start);
          words[*n_words].count = 1;
          (*n_words)++;
        }
        free(word_start);
        word_start = NULL;
        word_length = 0;
      }
    }
  }

  if (word_start != NULL) {
    word_start[word_length] = '\0';
    int found = 0;
    for (int j = 0; j < *n_words; j++) {
      if (strcmp(word_start, words[j].str) == 0) {
        words[j].count++;
        found = 1;
        break;
      }
    }
    if (!found) {
      words[*n_words].str = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
      strcpy(words[*n_words].str, word_start);
      words[*n_words].count = 1;
      (*n_words)++;
    }
    free(word_start);
  }
}

void print_words(word *words, int n_words) {
  qsort(words, n_words, sizeof(word), compare_words);

  for (int i = 0; i < n_words; i++) {
    printf("%s: %d\n", words[i].str, words[i].count);
  }
}

int main() {
  char text[] = "Hello world, this is a test. This is a test of the word count tool.";
  word words[1000];
  int n_words = 0;

  count_words(text, words, &n_words);
  print_words(words, n_words);

  return 0;
}