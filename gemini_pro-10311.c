//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 25

typedef struct {
  char word[MAX_WORD_LEN];
  int count;
} Word;

Word dictionary[MAX_WORDS];
int dictionary_size = 0;

int load_dictionary(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return -1;
  }

  char line[MAX_WORD_LEN];
  while (fgets(line, MAX_WORD_LEN, fp) != NULL) {
    if (strlen(line) > 0) {
      strcpy(dictionary[dictionary_size].word, line);
      dictionary[dictionary_size].count = 0;
      dictionary_size++;
    }
  }

  fclose(fp);

  return 0;
}

int check_spelling(const char *word) {
  for (int i = 0; i < dictionary_size; i++) {
    if (strcmp(dictionary[i].word, word) == 0) {
      return 1;
    }
  }

  return 0;
}

int main() {
  if (load_dictionary("dictionary.txt") != 0) {
    printf("Error loading dictionary.\n");
    return -1;
  }

  char input[MAX_WORD_LEN];
  while (1) {
    printf("Enter a word to check its spelling (or 'q' to quit): ");
    scanf("%s", input);

    if (strcmp(input, "q") == 0) {
      break;
    }

    int result = check_spelling(input);
    if (result == 1) {
      printf("%s is spelled correctly.\n", input);
    } else {
      printf("%s is not spelled correctly.\n", input);
    }
  }

  return 0;
}