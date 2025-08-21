//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the alien language alphabet
char alien_alphabet[] = "abcdefghijklmnopqrstuvwxyz";

// Define the English alphabet
char english_alphabet[] = "abcdefghijklmnopqrstuvwxyz";

// Define the translation table
char translation_table[26][26];

// Initialize the translation table
void init_translation_table() {
  for (int i = 0; i < 26; i++) {
    for (int j = 0; j < 26; j++) {
      translation_table[i][j] = ' ';
    }
  }
}

// Load the translation table from a file
void load_translation_table(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening translation table file");
    exit(1);
  }

  char line[256];
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *alien_char = strtok(line, ",");
    char *english_char = strtok(NULL, ",");
    int alien_index = strchr(alien_alphabet, *alien_char) - alien_alphabet;
    int english_index = strchr(english_alphabet, *english_char) - english_alphabet;
    translation_table[alien_index][english_index] = *english_char;
  }

  fclose(fp);
}

// Translate an alien word to English
char *translate_alien_word(char *alien_word) {
  char *english_word = malloc(strlen(alien_word) + 1);
  int i = 0;
  while (alien_word[i] != '\0') {
    int alien_index = strchr(alien_alphabet, alien_word[i]) - alien_alphabet;
    for (int j = 0; j < 26; j++) {
      if (translation_table[alien_index][j] != ' ') {
        english_word[i] = translation_table[alien_index][j];
        break;
      }
    }
    i++;
  }
  english_word[i] = '\0';
  return english_word;
}

// Translate an English word to alien
char *translate_english_word(char *english_word) {
  char *alien_word = malloc(strlen(english_word) + 1);
  int i = 0;
  while (english_word[i] != '\0') {
    int english_index = strchr(english_alphabet, english_word[i]) - english_alphabet;
    for (int j = 0; j < 26; j++) {
      if (translation_table[j][english_index] != ' ') {
        alien_word[i] = translation_table[j][english_index];
        break;
      }
    }
    i++;
  }
  alien_word[i] = '\0';
  return alien_word;
}

// Print the translation table
void print_translation_table() {
  printf("Translation table:\n");
  for (int i = 0; i < 26; i++) {
    printf("\t%c", alien_alphabet[i]);
  }
  printf("\n");
  for (int i = 0; i < 26; i++) {
    printf("%c\t", english_alphabet[i]);
    for (int j = 0; j < 26; j++) {
      printf("%c", translation_table[i][j]);
    }
    printf("\n");
  }
}

int main(int argc, char *argv[]) {
  // Check if the user has provided a translation table file
  if (argc < 2) {
    printf("Usage: %s translation_table_file\n", argv[0]);
    exit(1);
  }

  // Initialize the translation table
  init_translation_table();

  // Load the translation table from the file
  load_translation_table(argv[1]);

  // Print the translation table
  print_translation_table();

  // Translate an alien word to English
  char *alien_word = "abcde";
  char *english_word = translate_alien_word(alien_word);
  printf("Alien word: %s\n", alien_word);
  printf("English word: %s\n", english_word);

  // Translate an English word to alien
  char *english_word2 = "hello";
  char *alien_word2 = translate_english_word(english_word2);
  printf("English word: %s\n", english_word2);
  printf("Alien word: %s\n", alien_word2);

  return 0;
}