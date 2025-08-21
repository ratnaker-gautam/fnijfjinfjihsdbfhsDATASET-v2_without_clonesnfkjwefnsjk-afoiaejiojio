//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Global variables
const int MAX_LENGTH = 100;
const char *words[] = {"cat", "dog", "house", "car", "tree", "elephant"};
int misspelled_words = 0;

// Function to check if a word is misspelled
int is_misspelled(char *word) {
  int i;
  for (i = 0; i < strlen(word); i++) {
    if (word[i] != words[0][i]) {
      // If the current character is not in the list of correct words,
      // it's a misspelling!
      misspelled_words++;
      break;
    }
  }
  return misspelled_words;
}

int main() {
  // Surprise! You've entered a spell checking program!
  printf("😱 O_O You've entered a spell checking program! 😱 O_O\n");

  // Prompt user for a sentence
  char sentence[MAX_LENGTH];
  printf("Enter a sentence, and I'll check it for spelling errors: ");
  fgets(sentence, MAX_LENGTH, stdin);

  // Check the sentence for spelling errors
  int errors = 0;
  for (int i = 0; i < strlen(sentence); i++) {
    errors += is_misspelled(sentence + i);
  }

  // Print the results
  if (errors > 0) {
    printf("🔥 Oops! I found %d spelling errors in your sentence! 🔥\n", errors);
  } else {
    printf("😊 Great job! Your sentence has no spelling errors! 😊\n");
  }

  // Add some more surprises
  if (misspelled_words > 0) {
    printf("Surprise! I found some hidden eggs in your sentence! 🐣\n");
  }

  return 0;
}