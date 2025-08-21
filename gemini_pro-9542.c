//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1024
#define MAX_WORD_LENGTH 32

char *dictionary[MAX_WORDS];
int dictionary_size = 0;

void load_dictionary(char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening dictionary file: %s\n", filename);
    exit(1);
  }

  char line[MAX_WORD_LENGTH];
  while (fgets(line, sizeof(line), file) != NULL) {
    line[strcspn(line, "\n")] = '\0';  // Remove trailing newline
    dictionary[dictionary_size++] = strdup(line);
  }

  fclose(file);
}

int is_word_in_dictionary(char *word) {
  for (int i = 0; i < dictionary_size; i++) {
    if (strcmp(word, dictionary[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <dictionary_file> [text_file]\n", argv[0]);
    exit(1);
  }

  load_dictionary(argv[1]);

  char text[1024];
  if (argc == 3) {
    FILE *file = fopen(argv[2], "r");
    if (file == NULL) {
      fprintf(stderr, "Error opening text file: %s\n", argv[2]);
      exit(1);
    }

    while (fgets(text, sizeof(text), file) != NULL) {
      char *word_start = text;
      while (*word_start != '\0') {
        while (*word_start != '\0' && !isalpha(*word_start)) {
          word_start++;
        }

        if (*word_start == '\0') {
          break;
        }

        char *word_end = word_start;
        while (*word_end != '\0' && isalpha(*word_end)) {
          word_end++;
        }

        char word[MAX_WORD_LENGTH];
        strncpy(word, word_start, word_end - word_start);
        word[word_end - word_start] = '\0';

        if (!is_word_in_dictionary(word)) {
          printf("Misspelled word: %s\n", word);
        }

        word_start = word_end;
      }
    }

    fclose(file);
  } else {
    while (fgets(text, sizeof(text), stdin) != NULL) {
      char *word_start = text;
      while (*word_start != '\0') {
        while (*word_start != '\0' && !isalpha(*word_start)) {
          word_start++;
        }

        if (*word_start == '\0') {
          break;
        }

        char *word_end = word_start;
        while (*word_end != '\0' && isalpha(*word_end)) {
          word_end++;
        }

        char word[MAX_WORD_LENGTH];
        strncpy(word, word_start, word_end - word_start);
        word[word_end - word_start] = '\0';

        if (!is_word_in_dictionary(word)) {
          printf("Misspelled word: %s\n", word);
        }

        word_start = word_end;
      }
    }
  }

  return 0;
}