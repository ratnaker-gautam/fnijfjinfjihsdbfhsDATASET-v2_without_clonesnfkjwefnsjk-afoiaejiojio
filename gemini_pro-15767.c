//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
  char *word;
  int count;
} word_count;

int compare_word_counts(const void *a, const void *b) {
  const word_count *wa = (const word_count *)a;
  const word_count *wb = (const word_count *)b;

  return wb->count - wa->count;
}

int main() {
  char *text = "Lorem ipsum dolor sit amet, "
              "consectetur adipiscing elit. "
              "Maecenas eget lacus eget nunc "
              "laoreet suscipit. Sed eget "
              "tempus nulla. Donec pellentesque "
              "massa in arcu commodo, et "
              "tincidunt nisl ultricies. "
              "Maecenas et nisi eget nisi "
              "commodo tincidunt. Cras ut "
              "dapibus nunc. Maecenas mattis "
              "mi in lectus laoreet, vitae "
              "consectetur diam eleifend. "
              "Praesent et quam id libero "
              "ultricies aliquam et eget "
              "sapien.";

  char *words[MAX_WORDS];
  int word_counts[MAX_WORDS];
  int num_words = 0;

  char *token = strtok(text, " ");
  while (token != NULL) {
    int found = 0;
    for (int i = 0; i < num_words; i++) {
      if (strcmp(token, words[i]) == 0) {
        word_counts[i]++;
        found = 1;
        break;
      }
    }

    if (!found) {
      words[num_words] = strdup(token);
      word_counts[num_words] = 1;
      num_words++;
    }

    token = strtok(NULL, " ");
  }

  word_count word_counts_sorted[MAX_WORDS];
  for (int i = 0; i < num_words; i++) {
    word_counts_sorted[i].word = words[i];
    word_counts_sorted[i].count = word_counts[i];
  }

  qsort(word_counts_sorted, num_words, sizeof(word_count), compare_word_counts);

  printf("Word Frequency Count:\n");
  for (int i = 0; i < num_words; i++) {
    printf("%s: %d\n", word_counts_sorted[i].word, word_counts_sorted[i].count);
  }

  for (int i = 0; i < num_words; i++) {
    free(words[i]);
  }

  return 0;
}