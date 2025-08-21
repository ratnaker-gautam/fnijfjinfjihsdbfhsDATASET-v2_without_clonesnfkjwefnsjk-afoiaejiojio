//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in the dictionary
#define MAX_DICTIONARY_SIZE 10000

// Define the maximum number of suggestions
#define MAX_SUGGESTIONS 10

// Create a struct to store a word and its frequency
typedef struct {
  char word[MAX_WORD_LENGTH];
  int frequency;
} Word;

// Create a struct to store the dictionary
typedef struct {
  Word words[MAX_DICTIONARY_SIZE];
  int size;
} Dictionary;

// Create a struct to store the suggestions
typedef struct {
  char words[MAX_SUGGESTIONS][MAX_WORD_LENGTH];
  int size;
} Suggestions;

// Load the dictionary from a file
void load_dictionary(Dictionary *dictionary, char *filename) {
  // Open the file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  // Read each line from the file
  char line[MAX_WORD_LENGTH];
  while (fgets(line, MAX_WORD_LENGTH, file)) {
    // Remove the newline character from the line
    line[strcspn(line, "\n")] = '\0';

    // Add the word to the dictionary
    strcpy(dictionary->words[dictionary->size].word, line);
    dictionary->words[dictionary->size].frequency = 0;
    dictionary->size++;
  }

  // Close the file
  fclose(file);
}

// Calculate the Levenshtein distance between two strings
int levenshtein_distance(char *s1, char *s2) {
  // Create a matrix to store the distances
  int matrix[strlen(s1) + 1][strlen(s2) + 1];

  // Initialize the first row and column of the matrix
  for (int i = 0; i <= strlen(s1); i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= strlen(s2); j++) {
    matrix[0][j] = j;
  }

  // Calculate the distances
  for (int i = 1; i <= strlen(s1); i++) {
    for (int j = 1; j <= strlen(s2); j++) {
      int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
      matrix[i][j] = fmin(fmin(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1), matrix[i - 1][j - 1] + cost);
    }
  }

  // Return the distance
  return matrix[strlen(s1)][strlen(s2)];
}

// Generate suggestions for a misspelled word
Suggestions generate_suggestions(char *word, Dictionary *dictionary) {
  // Create a struct to store the suggestions
  Suggestions suggestions;
  suggestions.size = 0;

  // Iterate over the words in the dictionary
  for (int i = 0; i < dictionary->size; i++) {
    // Calculate the Levenshtein distance between the word and the dictionary word
    int distance = levenshtein_distance(word, dictionary->words[i].word);

    // If the distance is less than or equal to 2, add the word to the suggestions
    if (distance <= 2) {
      strcpy(suggestions.words[suggestions.size], dictionary->words[i].word);
      suggestions.size++;
    }
  }

  // Return the suggestions
  return suggestions;
}

// Print the suggestions
void print_suggestions(Suggestions *suggestions) {
  // Iterate over the suggestions
  for (int i = 0; i < suggestions->size; i++) {
    // Print the suggestion
    printf("%s\n", suggestions->words[i]);
  }
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user provided a dictionary file
  if (argc < 2) {
    printf("Usage: %s <dictionary file>", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Load the dictionary
  Dictionary dictionary;
  load_dictionary(&dictionary, argv[1]);

  // Get the misspelled word from the user
  char word[MAX_WORD_LENGTH];
  printf("Enter a misspelled word: ");
  scanf("%s", word);

  // Generate suggestions for the misspelled word
  Suggestions suggestions = generate_suggestions(word, &dictionary);

  // Print the suggestions
  printf("Suggestions:\n");
  print_suggestions(&suggestions);

  return EXIT_SUCCESS;
}