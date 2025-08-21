//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000

typedef struct {
  char *word;
  int count;
} WordCount;

bool is_word(char *word) {
  int i;
  for (i = 0; i < strlen(word); i++) {
    if (!isalpha(word[i])) {
      return false;
    }
  }
  return true;
}

void add_word(char *word, WordCount *word_counts, int *num_words) {
  int i;
  for (i = 0; i < *num_words; i++) {
    if (strcmp(word, word_counts[i].word) == 0) {
      word_counts[i].count++;
      return;
    }
  }
  if (*num_words >= MAX_WORDS) {
    printf("Error: Too many words.\n");
    exit(1);
  }
  word_counts[*num_words].word = strdup(word);
  word_counts[*num_words].count = 1;
  (*num_words)++;
}

void print_word_counts(WordCount *word_counts, int num_words) {
  int i;
  for (i = 0; i < num_words; i++) {
    printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
  }
}

int main(int argc, char *argv[]) {
  FILE *file;
  char *line = NULL;
  size_t len = 0;
  ssize_t read;
  WordCount word_counts[MAX_WORDS];
  int num_words = 0;

  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error: Could not open file.\n");
    return 1;
  }

  while ((read = getline(&line, &len, file))!= -1) {
    char *word = strtok(line, ",.!?;:");
    while (word!= NULL) {
      add_word(word, word_counts, &num_words);
      word = strtok(NULL, ",.!?;:");
    }
  }
  if (line!= NULL) {
    free(line);
  }

  fclose(file);

  print_word_counts(word_counts, num_words);

  return 0;
}