//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Helpful definitions
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Struct to hold word and its count
typedef struct word_count {
  char word[MAX_WORD_LENGTH];
  int count;
} word_count;

// Function to compare two words
int compare_words(const void *a, const void *b) {
  word_count *wa = (word_count *)a;
  word_count *wb = (word_count *)b;
  return strcmp(wa->word, wb->word);
}

// Function to print word and its count
void print_word_count(word_count *wc) {
  printf("%s: %d\n", wc->word, wc->count);
}

int main() {
  // Initialize variables
  char buf[1024];
  char *words[MAX_WORDS];
  int word_count[MAX_WORDS];
  int num_words = 0;

  // Get input text
  printf("Enter your text:\n");
  while (fgets(buf, sizeof(buf), stdin) != NULL) {
    // Tokenize the input
    char *token = strtok(buf, " ,.-?!");
    while (token != NULL) {
      // Convert to lowercase and add to array
      char *word = strdup(token);
      for (int i = 0; i < strlen(word); i++) {
        word[i] = tolower(word[i]);
      }
      words[num_words] = word;
      word_count[num_words] = 1;
      num_words++;

      // Get next token
      token = strtok(NULL, " ,.-?!");
    }
  }

  // Count word occurrences
  for (int i = 0; i < num_words; i++) {
    for (int j = i + 1; j < num_words; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        word_count[i]++;
        words[j] = NULL;
      }
    }
  }

  // Remove duplicate words
  int num_unique_words = 0;
  for (int i = 0; i < num_words; i++) {
    if (words[i] != NULL) {
      words[num_unique_words] = words[i];
      word_count[num_unique_words] = word_count[i];
      num_unique_words++;
    }
  }

  // Sort the words by count
  qsort(words, num_unique_words, sizeof(word_count), compare_words);

  // Print the word counts
  printf("\nWord Frequency Count:\n");
  for (int i = 0; i < num_unique_words; i++) {
    print_word_count(&words[i]);
  }

  // Free memory
  for (int i = 0; i < num_unique_words; i++) {
    free(words[i]);
  }

  return 0;
}