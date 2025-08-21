//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: statistical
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
  const word_count *wc1 = (const word_count *)a;
  const word_count *wc2 = (const word_count *)b;

  return wc2->count - wc1->count;
}

int main(void) {
  char *text = "This is a sample text for statistical analysis. This text contains multiple words that can be used to analyze the frequency of occurrence of each word. The goal of this analysis is to identify the most frequently occurring words and their respective counts. This information can be used to understand the overall theme and content of the text.";

  char *words[MAX_WORDS];
  int word_counts[MAX_WORDS];

  int num_words = 0;

  char *token = strtok(text, " ");
  while (token != NULL) {
    if (num_words >= MAX_WORDS) {
      fprintf(stderr, "Error: Too many words in text.\n");
      return EXIT_FAILURE;
    }

    words[num_words] = strdup(token);
    word_counts[num_words] = 1;

    num_words++;

    token = strtok(NULL, " ");
  }

  for (int i = 0; i < num_words; i++) {
    for (int j = i + 1; j < num_words; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        word_counts[i]++;
        word_counts[j] = 0;
      }
    }
  }

  word_count word_counts_sorted[MAX_WORDS];

  for (int i = 0; i < num_words; i++) {
    if (word_counts[i] > 0) {
      word_counts_sorted[i].word = words[i];
      word_counts_sorted[i].count = word_counts[i];
    }
  }

  qsort(word_counts_sorted, num_words, sizeof(word_count), compare_word_counts);

  printf("Word\tCount\n");
  for (int i = 0; i < num_words; i++) {
    if (word_counts_sorted[i].count > 0) {
      printf("%s\t%d\n", word_counts_sorted[i].word, word_counts_sorted[i].count);
    }
  }

  for (int i = 0; i < num_words; i++) {
    free(words[i]);
  }

  return EXIT_SUCCESS;
}