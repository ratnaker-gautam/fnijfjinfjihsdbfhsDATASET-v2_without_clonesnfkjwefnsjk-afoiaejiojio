//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the alien language dictionary
char *alien_dict[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"};

// Define the human language dictionary
char *human_dict[] = {"one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen", "seventeen", "eighteen", "nineteen", "twenty"};

// Function to translate alien language to human language
char *alien_to_human(char *alien_word) {
  int i;
  for (i = 0; i < 26; i++) {
    if (strcmp(alien_word, alien_dict[i]) == 0) {
      return human_dict[i];
    }
  }
  return NULL;
}

// Function to translate human language to alien language
char *human_to_alien(char *human_word) {
  int i;
  for (i = 0; i < 20; i++) {
    if (strcmp(human_word, human_dict[i]) == 0) {
      return alien_dict[i];
    }
  }
  return NULL;
}

// Main function
int main() {
  char alien_word[] = "a";
  char human_word[] = "one";

  // Translate alien language to human language
  char *translated_word = alien_to_human(alien_word);
  if (translated_word != NULL) {
    printf("The alien word '%s' translates to '%s' in human language.\n", alien_word, translated_word);
  } else {
    printf("The alien word '%s' is not found in the dictionary.\n", alien_word);
  }

  // Translate human language to alien language
  translated_word = human_to_alien(human_word);
  if (translated_word != NULL) {
    printf("The human word '%s' translates to '%s' in alien language.\n", human_word, translated_word);
  } else {
    printf("The human word '%s' is not found in the dictionary.\n", human_word);
  }

  return 0;
}