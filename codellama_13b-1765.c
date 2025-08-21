//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: excited
// Word Frequency Counter in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store word and its frequency
typedef struct {
  char word[20];
  int frequency;
} word_freq;

// Function to compare two word frequencies
int cmp(const void *a, const void *b) {
  return ((word_freq*)b)->frequency - ((word_freq*)a)->frequency;
}

// Function to sort words by frequency
void sort_words(word_freq *words, int n) {
  qsort(words, n, sizeof(word_freq), cmp);
}

// Function to print word frequencies
void print_freq(word_freq *words, int n) {
  for (int i = 0; i < n; i++) {
    printf("%s: %d\n", words[i].word, words[i].frequency);
  }
}

int main() {
  char str[1000];
  word_freq words[100];
  int n = 0;

  // Read string from user
  printf("Enter a string: ");
  fgets(str, 1000, stdin);

  // Split string into words
  char *word = strtok(str, " ");
  while (word != NULL) {
    // Check if word already exists
    int found = 0;
    for (int i = 0; i < n; i++) {
      if (strcmp(words[i].word, word) == 0) {
        found = 1;
        words[i].frequency++;
        break;
      }
    }

    // Add new word if not found
    if (!found) {
      strcpy(words[n].word, word);
      words[n].frequency = 1;
      n++;
    }

    // Get next word
    word = strtok(NULL, " ");
  }

  // Sort words by frequency
  sort_words(words, n);

  // Print word frequencies
  print_freq(words, n);

  return 0;
}