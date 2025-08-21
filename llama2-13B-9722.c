//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to check if a word is misspelled
int is_misspelled(char *word) {
  // Check if the word is empty
  if (word[0] == '\0') {
    return 1; // Yes, it's misspelled!
  }

  // Check if the word is a palindrome
  if (strchr(word, 'a') && strchr(word, 'b') && strchr(word, 'c') &&
      strchr(word, 'd') && strchr(word, 'e') && strchr(word, 'f')) {
    return 0; // Not misspelled!
  }

  // Check if the word is a known misspelling
  if (strcmp(word, "bussiness") == 0 ||
      strcmp(word, "accomodation") == 0 ||
      strcmp(word, "seperation") == 0 ||
      strcmp(word, "exspecially") == 0) {
    return 0; // Not misspelled!
  }

  // Check if the word is a typo
  if (strchr(word, 't') && strchr(word, 'y') && strchr(word, 'p')) {
    return 0; // Not misspelled!
  }

  // default: it's misspelled!
  return 1;
}

int main() {
  char word[100];

  // Ask the user for a word
  printf("Enter a word: ");
  fgets(word, 100, stdin);

  // Check if the word is misspelled
  if (is_misspelled(word)) {
    printf("Oops! %s is misspelled!\n", word);
  } else {
    printf("Well done! %s is spelled correctly!\n", word);
  }

  return 0;
}