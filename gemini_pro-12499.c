//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

typedef struct {
  char *word;
  int frequency;
} WordFrequency;

int compareWordFrequency(const void *a, const void *b) {
  const WordFrequency *wordFrequencyA = (const WordFrequency *)a;
  const WordFrequency *wordFrequencyB = (const WordFrequency *)b;

  return strcmp(wordFrequencyA->word, wordFrequencyB->word);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error opening file: %s\n", argv[1]);
    return 1;
  }

  char line[MAX_LINE_LENGTH];
  char word[MAX_WORD_LENGTH];
  int wordCount = 0;
  int uniqueWordCount = 0;
  int maxWordLength = 0;
  int minWordLength = MAX_WORD_LENGTH;
  int totalWordLength = 0;

  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    char *token = strtok(line, " ");
    while (token != NULL) {
      strcpy(word, token);
      wordCount++;
      int wordLength = strlen(word);
      totalWordLength += wordLength;
      if (wordLength > maxWordLength) {
        maxWordLength = wordLength;
      }
      if (wordLength < minWordLength) {
        minWordLength = wordLength;
      }
      token = strtok(NULL, " ");
    }
  }

  fclose(file);

  WordFrequency *wordFrequencies = malloc(sizeof(WordFrequency) * wordCount);
  int wordFrequencyIndex = 0;

  file = fopen(argv[1], "r");
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    char *token = strtok(line, " ");
    while (token != NULL) {
      strcpy(word, token);
      int found = 0;
      for (int i = 0; i < wordFrequencyIndex; i++) {
        if (strcmp(word, wordFrequencies[i].word) == 0) {
          wordFrequencies[i].frequency++;
          found = 1;
          break;
        }
      }
      if (!found) {
        wordFrequencies[wordFrequencyIndex].word = malloc(sizeof(char) * (strlen(word) + 1));
        strcpy(wordFrequencies[wordFrequencyIndex].word, word);
        wordFrequencies[wordFrequencyIndex].frequency = 1;
        wordFrequencyIndex++;
        uniqueWordCount++;
      }
      token = strtok(NULL, " ");
    }
  }

  fclose(file);

  qsort(wordFrequencies, wordFrequencyIndex, sizeof(WordFrequency), compareWordFrequency);

  printf("Word count: %d\n", wordCount);
  printf("Unique word count: %d\n", uniqueWordCount);
  printf("Max word length: %d\n", maxWordLength);
  printf("Min word length: %d\n", minWordLength);
  printf("Average word length: %.2f\n", (float)totalWordLength / wordCount);

  for (int i = 0; i < wordFrequencyIndex; i++) {
    printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
  }

  return 0;
}