//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Alien language alphabet
char alien_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";

// Define the English language alphabet
char english_alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Define the translation table
char translation_table[256][256];

// Initialize the translation table
void init_translation_table() {
  for (int i = 0; i < 256; i++) {
    for (int j = 0; j < 256; j++) {
      translation_table[i][j] = ' ';
    }
  }

  // Add the Alien to English translations
  for (int i = 0; i < strlen(alien_alphabet); i++) {
    translation_table[(int)alien_alphabet[i]][(int)english_alphabet[i]] = english_alphabet[i];
  }

  // Add the English to Alien translations
  for (int i = 0; i < strlen(english_alphabet); i++) {
    translation_table[(int)english_alphabet[i]][(int)alien_alphabet[i]] = alien_alphabet[i];
  }
}

// Translate a string from Alien to English
char *alien_to_english(char *alien_string) {
  char *english_string = malloc(strlen(alien_string) + 1);
  for (int i = 0; i < strlen(alien_string); i++) {
    english_string[i] = translation_table[(int)alien_string[i]][(int)' '];
  }
  english_string[strlen(alien_string)] = '\0';
  return english_string;
}

// Translate a string from English to Alien
char *english_to_alien(char *english_string) {
  char *alien_string = malloc(strlen(english_string) + 1);
  for (int i = 0; i < strlen(english_string); i++) {
    alien_string[i] = translation_table[(int)' '][(int)english_string[i]];
  }
  alien_string[strlen(english_string)] = '\0';
  return alien_string;
}

// Print the translation table
void print_translation_table() {
  printf("Translation Table:\n");
  for (int i = 0; i < 256; i++) {
    for (int j = 0; j < 256; j++) {
      printf("%c -> %c  ", alien_alphabet[i], english_alphabet[j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the translation table
  init_translation_table();

  // Print the translation table
  print_translation_table();

  // Translate a string from Alien to English
  char *alien_string = "Hello, World!";
  char *english_string = alien_to_english(alien_string);
  printf("Alien: %s\n", alien_string);
  printf("English: %s\n", english_string);
  free(english_string);

  // Translate a string from English to Alien
  english_string = "Hello, World!";
  alien_string = english_to_alien(english_string);
  printf("English: %s\n", english_string);
  printf("Alien: %s\n", alien_string);
  free(alien_string);

  return 0;
}