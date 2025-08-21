//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
  char *word;
  int count;
} word_t;

int compare_words(const void *a, const void *b) {
  word_t *wa = (word_t *)a;
  word_t *wb = (word_t *)b;
  return strcmp(wa->word, wb->word);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return 1;
  }

  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  word_t words[MAX_WORDS];
  int num_words = 0;

  while ((read = getline(&line, &len, fp)) != -1) {
    char *word = strtok(line, " \n\t");
    while (word != NULL) {
      int found = 0;
      for (int i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
          words[i].count++;
          found = 1;
          break;
        }
      }
      if (!found) {
        words[num_words].word = strdup(word);
        words[num_words].count = 1;
        num_words++;
      }
      word = strtok(NULL, " \n\t");
    }
  }

  qsort(words, num_words, sizeof(word_t), compare_words);

  for (int i = 0; i < num_words; i++) {
    printf("%s: %d\n", words[i].word, words[i].count);
  }

  for (int i = 0; i < num_words; i++) {
    free(words[i].word);
  }

  free(line);
  fclose(fp);

  return 0;
}