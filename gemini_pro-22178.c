//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
  char word[MAX_WORD_LENGTH + 1];
  int count;
} Word;

int compareWords(const void *a, const void *b) {
  Word *word1 = (Word *)a;
  Word *word2 = (Word *)b;
  return strcmp(word1->word, word2->word);
}

int main() {
  // Create an array of words and initialize the count to 0
  Word words[MAX_WORDS];
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i].count = 0;
  }

  // Read the input file
  FILE *inputFile = fopen("input.txt", "r");
  if (inputFile == NULL) {
    printf("Error: Could not open input file.\n");
    return 1;
  }

  // Read each word from the input file and update the count
  char word[MAX_WORD_LENGTH + 1];
  while (fscanf(inputFile, "%s", word) != EOF) {
    // Convert the word to lowercase
    for (int i = 0; i < strlen(word); i++) {
      word[i] = tolower(word[i]);
    }

    // Find the word in the array of words
    int index = -1;
    for (int i = 0; i < MAX_WORDS; i++) {
      if (strcmp(words[i].word, word) == 0) {
        index = i;
        break;
      }
    }

    // If the word is not found, add it to the array
    if (index == -1) {
      strcpy(words[MAX_WORDS - 1].word, word);
      index = MAX_WORDS - 1;
    }

    // Increment the count of the word
    words[index].count++;
  }

  // Close the input file
  fclose(inputFile);

  // Sort the array of words by count
  qsort(words, MAX_WORDS, sizeof(Word), compareWords);

  // Print the words and their counts
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].count > 0) {
      printf("%s: %d\n", words[i].word, words[i].count);
    }
  }

  return 0;
}