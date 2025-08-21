//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 30
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
  char word[MAX_WORD_LENGTH];
  int frequency;
} DictionaryEntry;

DictionaryEntry dictionary[MAX_DICTIONARY_SIZE];
int dictionarySize = 0;

void loadDictionary(char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening dictionary file: %s\n", filename);
    exit(1);
  }

  char line[MAX_WORD_LENGTH];
  while (fgets(line, MAX_WORD_LENGTH, file) != NULL) {
    // Remove newline character
    line[strcspn(line, "\n")] = 0;

    // Convert word to lowercase
    for (int i = 0; i < strlen(line); i++) {
      line[i] = tolower(line[i]);
    }

    // Add word to dictionary
    strcpy(dictionary[dictionarySize].word, line);
    dictionary[dictionarySize].frequency = 0;
    dictionarySize++;
  }

  fclose(file);
}

int compareWords(const void *a, const void *b) {
  DictionaryEntry *entry1 = (DictionaryEntry *)a;
  DictionaryEntry *entry2 = (DictionaryEntry *)b;

  return strcmp(entry1->word, entry2->word);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <dictionary file>\n", argv[0]);
    exit(1);
  }

  loadDictionary(argv[1]);

  // Sort the dictionary
  qsort(dictionary, dictionarySize, sizeof(DictionaryEntry), compareWords);

  // Get input from user
  char input[MAX_WORD_LENGTH];
  printf("Enter a word: ");
  scanf("%s", input);

  // Convert word to lowercase
  for (int i = 0; i < strlen(input); i++) {
    input[i] = tolower(input[i]);
  }

  // Find word in dictionary
  DictionaryEntry *result = bsearch(input, dictionary, dictionarySize, sizeof(DictionaryEntry), compareWords);

  // Check if word was found
  if (result == NULL) {
    printf("Word not found in dictionary.\n");
  } else {
    printf("Word found in dictionary.\n");
  }

  return 0;
}