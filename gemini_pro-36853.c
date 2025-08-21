//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUF_SIZE 1024
#define MAX_WORDS 1000

typedef struct word {
  char *word;
  int count;
} word_t;

word_t *words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
  int i;
  for (i = 0; i < num_words; i++) {
    if (strcmp(words[i]->word, word) == 0) {
      words[i]->count++;
      return;
    }
  }

  if (num_words == MAX_WORDS) {
    fprintf(stderr, "Error: Too many words.\n");
    exit(EXIT_FAILURE);
  }

  words[num_words] = malloc(sizeof(word_t));
  words[num_words]->word = strdup(word);
  words[num_words]->count = 1;
  num_words++;
}

void print_words() {
  int i;
  for (i = 0; i < num_words; i++) {
    printf("%s: %d\n", words[i]->word, words[i]->count);
  }
}

void free_words() {
  int i;
  for (i = 0; i < num_words; i++) {
    free(words[i]->word);
    free(words[i]);
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  char buf[BUF_SIZE];
  while (fgets(buf, BUF_SIZE, fp) != NULL) {
    char *word = strtok(buf, " \t\n");
    while (word != NULL) {
      add_word(word);
      word = strtok(NULL, " \t\n");
    }
  }

  fclose(fp);

  print_words();

  free_words();

  return EXIT_SUCCESS;
}