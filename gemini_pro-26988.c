//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of players
#define MAX_PLAYERS 4

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the Levenshtein distance matrix
int distance_matrix[MAX_PLAYERS][MAX_PLAYERS];

// Define the list of words
char *words[MAX_PLAYERS];

// Define the current player
int current_player;

// Define the current word
char *current_word;

// Initialize the Levenshtein distance matrix
void init_distance_matrix() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    for (int j = 0; j < MAX_PLAYERS; j++) {
      distance_matrix[i][j] = -1;
    }
  }
}

// Calculate the Levenshtein distance between two words
int levenshtein_distance(char *word1, char *word2) {
  int len1 = strlen(word1);
  int len2 = strlen(word2);

  // Create a matrix to store the Levenshtein distances
  int matrix[len1 + 1][len2 + 1];

  // Initialize the first row and column of the matrix
  for (int i = 0; i <= len1; i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= len2; j++) {
    matrix[0][j] = j;
  }

  // Calculate the Levenshtein distances
  for (int i = 1; i <= len1; i++) {
    for (int j = 1; j <= len2; j++) {
      if (word1[i - 1] == word2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        matrix[i][j] = 1 + fmin(matrix[i - 1][j], fmin(matrix[i][j - 1], matrix[i - 1][j - 1]));
      }
    }
  }

  // Return the Levenshtein distance
  return matrix[len1][len2];
}

// Get the next word from the current player
char *get_next_word() {
  // Get the input from the current player
  char *word = malloc(MAX_WORD_LENGTH * sizeof(char));
  printf("Player %d, enter your word: ", current_player + 1);
  scanf("%s", word);

  // Return the word
  return word;
}

// Update the Levenshtein distance matrix
void update_distance_matrix() {
  // Calculate the Levenshtein distance between the current word and all the other words
  for (int i = 0; i < MAX_PLAYERS; i++) {
    if (i != current_player) {
      distance_matrix[current_player][i] = levenshtein_distance(current_word, words[i]);
    }
  }
}

// Print the Levenshtein distance matrix
void print_distance_matrix() {
  // Print the header
  printf("Levenshtein Distance Matrix:\n");
  printf("    ");
  for (int i = 0; i < MAX_PLAYERS; i++) {
    printf("Player %d ", i + 1);
  }
  printf("\n");

  // Print the rows
  for (int i = 0; i < MAX_PLAYERS; i++) {
    printf("Player %d ", i + 1);
    for (int j = 0; j < MAX_PLAYERS; j++) {
      if (distance_matrix[i][j] == -1) {
        printf("  - ");
      } else {
        printf("%3d ", distance_matrix[i][j]);
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the Levenshtein distance matrix
  init_distance_matrix();

  // Get the words from the players
  for (int i = 0; i < MAX_PLAYERS; i++) {
    words[i] = get_next_word();
  }

  // Update the Levenshtein distance matrix
  update_distance_matrix();

  // Print the Levenshtein distance matrix
  print_distance_matrix();

  return 0;
}