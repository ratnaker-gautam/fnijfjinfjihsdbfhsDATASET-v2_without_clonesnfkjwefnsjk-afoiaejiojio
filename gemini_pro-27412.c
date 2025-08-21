//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 256
#define MAX_DICTIONARY_SIZE 10000

// Function to load the dictionary into a hash table
void load_dictionary(char *filename, char *dictionary[MAX_DICTIONARY_SIZE]) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening dictionary file: %s\n", filename);
    exit(1);
  }

  char buffer[MAX_WORD_LENGTH];
  int i = 0;
  while (fgets(buffer, MAX_WORD_LENGTH, file) != NULL) {
    // Remove the newline character from the word
    buffer[strcspn(buffer, "\n")] = '\0';

    // Convert the word to lowercase
    for (int j = 0; buffer[j] != '\0'; j++) {
      buffer[j] = tolower(buffer[j]);
    }

    // Add the word to the dictionary
    dictionary[i] = strdup(buffer);
    i++;
  }

  fclose(file);
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(char *word, char *dictionary[MAX_DICTIONARY_SIZE]) {
  for (int i = 0; i < MAX_DICTIONARY_SIZE; i++) {
    if (dictionary[i] != NULL && strcmp(word, dictionary[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

// Function to check the spelling of a word
int check_spelling(char *word, char *dictionary[MAX_DICTIONARY_SIZE]) {
  // Convert the word to lowercase
  for (int i = 0; word[i] != '\0'; i++) {
    word[i] = tolower(word[i]);
  }

  // Check if the word is in the dictionary
  if (is_word_in_dictionary(word, dictionary)) {
    return 1;
  } else {
    return 0;
  }
}

// Function to print the suggestions for a misspelled word
void print_suggestions(char *word, char *dictionary[MAX_DICTIONARY_SIZE]) {
  // Convert the word to lowercase
  for (int i = 0; word[i] != '\0'; i++) {
    word[i] = tolower(word[i]);
  }

  // Iterate over all the words in the dictionary
  for (int i = 0; i < MAX_DICTIONARY_SIZE; i++) {
    if (dictionary[i] != NULL) {
      // Check if the word is similar to the misspelled word
      if (strcmp(word, dictionary[i]) <= 2) {
        printf("%s\n", dictionary[i]);
      }
    }
  }
}

// Main function
int main() {
  // Load the dictionary into a hash table
  char *dictionary[MAX_DICTIONARY_SIZE];
  load_dictionary("dictionary.txt", dictionary);

  // Get the word to be checked from the user
  char word[MAX_WORD_LENGTH];
  printf("Enter a word to be checked: ");
  scanf("%s", word);

  // Check the spelling of the word
  if (check_spelling(word, dictionary)) {
    printf("The word is spelled correctly.\n");
  } else {
    printf("The word is spelled incorrectly.\n");
    printf("Suggestions:\n");
    print_suggestions(word, dictionary);
  }

  return 0;
}