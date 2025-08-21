//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: brave
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define MAX_WORDS 100
#define MAX_LENGTH 100

typedef struct {
  char *word;
  int count;
} WordCount;

int compareWords(const void *a, const void *b) {
  WordCount *wa = (WordCount *)a;
  WordCount *wb = (WordCount *)b;
  return wb->count - wa->count;
}

int main() {
  char buffer[10240];
  char *words[MAX_WORDS];
  int counts[MAX_WORDS];
  int wordCount = 0;
  int totalWords = 0;
  srand(time(NULL));

  // Get input from the user.
  printf("Enter some text: ");
  fgets(buffer, sizeof(buffer), stdin);

  // Tokenize the input into words.
  char *token = strtok(buffer, " ");
  while (token != NULL) {
    words[wordCount] = token;
    counts[wordCount] = 0;
    wordCount++;
    totalWords++;
    token = strtok(NULL, " ");
  }

  // Count the occurrences of each word.
  for (int i = 0; i < wordCount; i++) {
    for (int j = 0; j < totalWords; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        counts[i]++;
      }
    }
  }

  // Sort the words by count.
  qsort(words, wordCount, sizeof(WordCount), compareWords);

  // Print the top 10 most frequently used words.
  printf("The top 10 most frequently used words are:\n");
  for (int i = 0; i < 10; i++) {
    printf("%s: %d\n", words[i], counts[i]);
  }

  return 0;
}