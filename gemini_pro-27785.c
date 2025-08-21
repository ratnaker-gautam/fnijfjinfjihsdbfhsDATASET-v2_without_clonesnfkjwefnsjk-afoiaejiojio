//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} Word;

int compareWords(const void *a, const void *b) {
  return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

int main() {
  FILE *fp;
  char buffer[1024];
  char *token;
  Word words[MAX_WORDS];
  int numWords = 0;

  // Read the dictionary into an array of Word structs
  fp = fopen("dictionary.txt", "r");
  if (fp == NULL) {
    perror("Error opening dictionary file");
    return EXIT_FAILURE;
  }

  while (fgets(buffer, sizeof(buffer), fp)) {
    token = strtok(buffer, " \n");
    while (token != NULL) {
      strcpy(words[numWords].word, token);
      words[numWords].count = 0;
      numWords++;
      token = strtok(NULL, " \n");
    }
  }
  fclose(fp);

  // Sort the dictionary in alphabetical order
  qsort(words, numWords, sizeof(Word), compareWords);

  // Read the text file into a buffer
  fp = fopen("text.txt", "r");
  if (fp == NULL) {
    perror("Error opening text file");
    return EXIT_FAILURE;
  }

  while (fgets(buffer, sizeof(buffer), fp)) {
    // Tokenize the text file
    token = strtok(buffer, " ,.;:!?\n");
    while (token != NULL) {
      // Convert the token to lowercase
      for (int i = 0; token[i] != '\0'; i++) {
        token[i] = tolower(token[i]);
      }

      // Search for the token in the dictionary
      int index = bsearch(token, words, numWords, sizeof(Word), compareWords);
      if (index == -1) {
        printf("%s\n", token);
      } else {
        words[index].count++;
      }

      token = strtok(NULL, " ,.;:!?\n");
    }
  }
  fclose(fp);

  // Print the misspelled words and their counts
  for (int i = 0; i < numWords; i++) {
    if (words[i].count == 0) {
      printf("%s\n", words[i].word);
    }
  }

  return EXIT_SUCCESS;
}