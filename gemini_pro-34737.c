//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the alien language alphabet
char alien_alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Define the English alphabet
char english_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";

// Define the translation table
char translation_table[256];

// Initialize the translation table
void init_translation_table() {
  for (int i = 0; i < 256; i++) {
    translation_table[i] = i;
  }

  for (int i = 0; i < strlen(alien_alphabet); i++) {
    translation_table[(int)alien_alphabet[i]] = english_alphabet[i];
  }
}

// Translate an alien string to English
char *translate_alien_to_english(char *alien_string) {
  char *english_string = malloc(strlen(alien_string) + 1);
  for (int i = 0; i < strlen(alien_string); i++) {
    english_string[i] = translation_table[(int)alien_string[i]];
  }
  english_string[strlen(alien_string)] = '\0';
  return english_string;
}

// Translate an English string to alien
char *translate_english_to_alien(char *english_string) {
  char *alien_string = malloc(strlen(english_string) + 1);
  for (int i = 0; i < strlen(english_string); i++) {
    alien_string[i] = translation_table[(int)english_string[i]];
  }
  alien_string[strlen(english_string)] = '\0';
  return alien_string;
}

// Main function
int main() {
  // Initialize the translation table
  init_translation_table();

  // Get the alien string from the user
  char alien_string[256];
  printf("Enter the alien string: ");
  scanf("%s", alien_string);

  // Translate the alien string to English
  char *english_string = translate_alien_to_english(alien_string);

  // Print the English translation
  printf("English translation: %s\n", english_string);

  // Free the allocated memory
  free(english_string);

  return 0;
}