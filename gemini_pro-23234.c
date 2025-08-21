//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 100

char *words[MAX_WORDS];
int num_words = 0;

void read_words(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  char line[MAX_LENGTH];
  while (fgets(line, MAX_LENGTH, fp) != NULL) {
    char *word = strtok(line, " ,.-");
    while (word != NULL) {
      words[num_words++] = strdup(word);
      word = strtok(NULL, " ,.-");
    }
  }

  fclose(fp);
}

void summarize_text() {
  int i, j;
  for (i = 0; i < num_words; i++) {
    for (j = i + 1; j < num_words; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        free(words[j]);
        words[j] = NULL;
      }
    }
  }

  int num_unique_words = 0;
  for (i = 0; i < num_words; i++) {
    if (words[i] != NULL) {
      num_unique_words++;
    }
  }

  printf("The text contains %d unique words.\n", num_unique_words);
  printf("The most frequent words are:\n");
  for (i = 0; i < num_unique_words; i++) {
    int count = 0;
    for (j = 0; j < num_words; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        count++;
      }
    }
    printf("%s: %d\n", words[i], count);
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  read_words(argv[1]);
  summarize_text();

  for (int i = 0; i < num_words; i++) {
    if (words[i] != NULL) {
      free(words[i]);
    }
  }

  return EXIT_SUCCESS;
}