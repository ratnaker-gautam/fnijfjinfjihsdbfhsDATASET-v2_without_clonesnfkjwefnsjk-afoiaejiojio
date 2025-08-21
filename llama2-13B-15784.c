//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_COUNT 1000

// Global variables
int word_count[MAX_WORD_COUNT] = {0};
int current_word = 0;

// Function to count words
void count_words(const char* sentence) {
  int i, j;

  // Tokenize the sentence
  for (i = 0; sentence[i] != '\0'; i++) {
    if (sentence[i] == ' ' || sentence[i] == '\t') {
      // Check if the current word is already in the word count array
      for (j = 0; j < current_word; j++) {
        if (word_count[j] == sentence[i]) {
          // Increment the count of the current word
          word_count[j]++;
          break;
        }
      }

      // If the current word is not in the array, add it
      if (j == current_word) {
        word_count[current_word] = 1;
        current_word++;
      }
    }
  }
}

// Main function
int main() {
  // Initialize the word count array
  for (int i = 0; i < MAX_WORD_COUNT; i++) {
    word_count[i] = 0;
  }

  // Get the sentence from the user
  printf("Enter a sentence: ");
  char sentence[100];
  fgets(sentence, 100, stdin);

  // Count the words in the sentence
  count_words(sentence);

  // Print the word count
  printf("Word Count:\n");
  for (int i = 0; i < current_word; i++) {
    printf("%d. %s\n", i + 1, word_count[i] == 1 ? sentence : "");
  }

  return 0;
}