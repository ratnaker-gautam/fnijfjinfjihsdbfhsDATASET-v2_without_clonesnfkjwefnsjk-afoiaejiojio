//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
  char *word;
  int count;
} word_t;

int compare_words(const void *a, const void *b) {
  const word_t *wa = (const word_t *)a;
  const word_t *wb = (const word_t *)b;
  return strcmp(wa->word, wb->word);
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char buf[BUFSIZ];
  word_t words[MAX_WORDS];
  int nwords = 0;

  while (fgets(buf, sizeof(buf), fp) != NULL) {
    char *word = strtok(buf, " \t\n");
    while (word != NULL) {
      int i;
      for (i = 0; i < nwords; i++) {
        if (strcmp(word, words[i].word) == 0) {
          words[i].count++;
          break;
        }
      }
      if (i == nwords) {
        words[nwords].word = strdup(word);
        words[nwords].count = 1;
        nwords++;
      }
      word = strtok(NULL, " \t\n");
    }
  }

  fclose(fp);

  qsort(words, nwords, sizeof(word_t), compare_words);

  for (int i = 0; i < nwords; i++) {
    printf("%s: %d\n", words[i].word, words[i].count);
  }

  return EXIT_SUCCESS;
}