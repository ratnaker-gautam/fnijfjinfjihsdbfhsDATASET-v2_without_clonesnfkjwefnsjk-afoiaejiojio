//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 256
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} dictionary_entry;

dictionary_entry dictionary[MAX_DICTIONARY_SIZE];
int dictionary_size = 0;

int load_dictionary(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return -1;
  }

  char line[MAX_WORD_LENGTH];
  while (fgets(line, MAX_WORD_LENGTH, file)) {
    int len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';  // Remove the newline character
    }
    if (strlen(line) > 0) {
      strcpy(dictionary[dictionary_size].word, line);
      dictionary[dictionary_size].count = 0;
      dictionary_size++;
    }
  }

  fclose(file);

  return 0;
}

int check_spelling(const char *word) {
  int i;

  for (i = 0; i < dictionary_size; i++) {
    if (strcmp(word, dictionary[i].word) == 0) {
      return 1;  // Word is in the dictionary
    }
  }

  return 0;  // Word is not in the dictionary
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <dictionary_file>\n", argv[0]);
    return 1;
  }

  if (load_dictionary(argv[1]) != 0) {
    printf("Error loading dictionary file.\n");
    return 1;
  }

  char word[MAX_WORD_LENGTH];
  while (1) {
    printf("Enter a word (or q to quit): ");
    scanf("%s", word);

    if (strcmp(word, "q") == 0) {
      break;
    }

    if (check_spelling(word)) {
      printf("%s is in the dictionary.\n", word);
    } else {
      printf("%s is not in the dictionary.\n", word);
    }
  }

  return 0;
}