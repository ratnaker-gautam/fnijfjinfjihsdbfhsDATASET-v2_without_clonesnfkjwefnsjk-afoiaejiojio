//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} Word;

// Function to compare two words
int compareWords(const void *a, const void *b) {
  Word *word1 = (Word *)a;
  Word *word2 = (Word *)b;
  return strcmp(word1->word, word2->word);
}

// Function to read words from a file
int readWords(const char *filename, Word *words) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  int count = 0;
  char buffer[MAX_WORD_LENGTH];
  while (fgets(buffer, MAX_WORD_LENGTH, fp) != NULL) {
    // Remove newline character
    buffer[strcspn(buffer, "\n")] = '\0';

    // Convert to lowercase
    for (int i = 0; i < strlen(buffer); i++) {
      buffer[i] = tolower(buffer[i]);
    }

    // Add word to array
    strcpy(words[count].word, buffer);
    words[count].count = 0;
    count++;
  }

  fclose(fp);
  return count;
}

// Function to check spelling of a word
int checkSpelling(const char *word, Word *words, int count) {
  // Convert word to lowercase
  char lowerWord[MAX_WORD_LENGTH];
  strcpy(lowerWord, word);
  for (int i = 0; i < strlen(lowerWord); i++) {
    lowerWord[i] = tolower(lowerWord[i]);
  }

  // Binary search for word
  int low = 0;
  int high = count - 1;
  while (low <= high) {
    int mid = (low + high) / 2;
    int result = strcmp(lowerWord, words[mid].word);
    if (result == 0) {
      return 1;  // Word is spelled correctly
    } else if (result < 0) {
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  return 0;  // Word is spelled incorrectly
}

// Function to print misspelled words
void printMisspelledWords(const char *filename, Word *words, int count) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return;
  }

  char buffer[MAX_WORD_LENGTH];
  while (fgets(buffer, MAX_WORD_LENGTH, fp) != NULL) {
    // Remove newline character
    buffer[strcspn(buffer, "\n")] = '\0';

    // Check spelling of word
    if (!checkSpelling(buffer, words, count)) {
      printf("%s\n", buffer);
    }
  }

  fclose(fp);
}

int main() {
  // Read words from dictionary
  Word words[MAX_WORDS];
  int count = readWords("dictionary.txt", words);
  if (count == -1) {
    return EXIT_FAILURE;
  }

  // Sort words alphabetically
  qsort(words, count, sizeof(Word), compareWords);

  // Check spelling of words in document
  printMisspelledWords("document.txt", words, count);

  return EXIT_SUCCESS;
}