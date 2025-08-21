//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICT_SIZE 10000

// Structure to store a word and its frequency
typedef struct {
  char word[MAX_WORD_LENGTH];
  int frequency;
} Word;

// Create a new dictionary
Word* create_dictionary(const char* filename) {
  // Open the dictionary file
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening dictionary file");
    exit(EXIT_FAILURE);
  }

  // Allocate memory for the dictionary
  Word* dictionary = malloc(sizeof(Word) * MAX_DICT_SIZE);
  if (dictionary == NULL) {
    perror("Error allocating memory for dictionary");
    exit(EXIT_FAILURE);
  }

  // Read the words from the file
  int i = 0;
  while (fscanf(file, "%s", dictionary[i].word) != EOF) {
    dictionary[i].frequency = 0;
    i++;
  }

  // Close the file
  fclose(file);

  // Return the dictionary
  return dictionary;
}

// Check if a word is in the dictionary
int is_in_dictionary(const char* word, const Word* dictionary, int size) {
  for (int i = 0; i < size; i++) {
    if (strcmp(word, dictionary[i].word) == 0) {
      return 1;
    }
  }

  return 0;
}

// Find the closest word in the dictionary to a given word
char* find_closest_word(const char* word, const Word* dictionary, int size) {
  // Initialize the closest word to the empty string
  char* closest_word = "";

  // Find the minimum distance between the word and any word in the dictionary
  int min_distance = MAX_WORD_LENGTH;
  for (int i = 0; i < size; i++) {
    int distance = levenshtein_distance(word, dictionary[i].word);
    if (distance < min_distance) {
      min_distance = distance;
      closest_word = dictionary[i].word;
    }
  }

  // Return the closest word
  return closest_word;
}

// Calculate the Levenshtein distance between two strings
int levenshtein_distance(const char* s1, const char* s2) {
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
      if (s1[i - 1] == s2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        matrix[i][j] = fmin(fmin(matrix[i - 1][j], matrix[i][j - 1]), matrix[i - 1][j - 1]) + 1;
      }
    }
  }

  // Return the distance
  return matrix[strlen(s1)][strlen(s2)];
}

// Get a word from the user
char* get_word() {
  // Allocate memory for the word
  char* word = malloc(sizeof(char) * MAX_WORD_LENGTH);
  if (word == NULL) {
    perror("Error allocating memory for word");
    exit(EXIT_FAILURE);
  }

  // Get the word from the user
  printf("Enter a word: ");
  scanf("%s", word);

  // Return the word
  return word;
}

// Print the closest word to the user
void print_closest_word(const char* word, const char* closest_word) {
  printf("The closest word to %s is %s\n", word, closest_word);
}

// Free the memory allocated for the dictionary
void free_dictionary(Word* dictionary) {
  free(dictionary);
}

// Main function
int main() {
  // Create the dictionary
  Word* dictionary = create_dictionary("dictionary.txt");

  // Get a word from the user
  char* word = get_word();

  // Check if the word is in the dictionary
  if (is_in_dictionary(word, dictionary, MAX_DICT_SIZE)) {
    printf("%s is in the dictionary\n", word);
  } else {
    // Find the closest word to the word
    char* closest_word = find_closest_word(word, dictionary, MAX_DICT_SIZE);

    // Print the closest word to the user
    print_closest_word(word, closest_word);
  }

  // Free the memory allocated for the dictionary
  free_dictionary(dictionary);

  // Free the memory allocated for the word
  free(word);

  return 0;
}