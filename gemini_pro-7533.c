//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <string.h>

// Define the alien language dictionary
char *alien_dict[] = {
  "a", "b", "c", "d", "e", "f", "g", "h", "i", "j",
  "k", "l", "m", "n", "o", "p", "q", "r", "s", "t",
  "u", "v", "w", "x", "y", "z"
};

// Define the English language dictionary
char *english_dict[] = {
  "alpha", "bravo", "charlie", "delta", "echo", "foxtrot",
  "golf", "hotel", "india", "juliet", "kilo", "lima",
  "mike", "november", "oscar", "papa", "quebec", "romeo",
  "sierra", "tango", "uniform", "victor", "whiskey", "xray",
  "yankee", "zulu"
};

// Translate an alien word to English
char *alien_to_english(char *alien_word) {
  int i;

  // Find the alien word in the alien dictionary
  for (i = 0; i < 26; i++) {
    if (strcmp(alien_word, alien_dict[i]) == 0) {
      // Return the corresponding English word
      return english_dict[i];
    }
  }

  // If the alien word is not found, return NULL
  return NULL;
}

// Translate an English word to alien
char *english_to_alien(char *english_word) {
  int i;

  // Find the English word in the English dictionary
  for (i = 0; i < 26; i++) {
    if (strcmp(english_word, english_dict[i]) == 0) {
      // Return the corresponding alien word
      return alien_dict[i];
    }
  }

  // If the English word is not found, return NULL
  return NULL;
}

// Main function
int main(void) {
  char alien_word[] = "abc";
  char english_word[] = "alpha";

  // Translate the alien word to English
  printf("%s (alien) = %s (english)\n", alien_word, alien_to_english(alien_word));

  // Translate the English word to alien
  printf("%s (english) = %s (alien)\n", english_word, english_to_alien(english_word));

  return 0;
}