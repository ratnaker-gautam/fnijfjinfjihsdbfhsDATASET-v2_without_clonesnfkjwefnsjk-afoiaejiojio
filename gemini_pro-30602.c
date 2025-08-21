//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

char *words[MAX_WORDS];
int num_words;

void read_words(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *word = strtok(line, " ");
    while (word != NULL) {
      if (num_words < MAX_WORDS) {
        words[num_words] = strdup(word);
        num_words++;
      }
      word = strtok(NULL, " ");
    }
  }

  fclose(fp);
}

void summarize(char *filename) {
  read_words(filename);

  int i, j;
  for (i = 0; i < num_words; i++) {
    int count = 0;
    for (j = 0; j < num_words; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        count++;
      }
    }
    if (count > 1) {
      printf("%s: %d\n", words[i], count);
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  summarize(argv[1]);

  return EXIT_SUCCESS;
}