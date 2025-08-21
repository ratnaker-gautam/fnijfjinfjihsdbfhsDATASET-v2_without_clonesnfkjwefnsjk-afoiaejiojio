//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the game board
#define SIZE 4

// Define the number of cards in the game
#define NUM_CARDS 8

// Define the card values
char values[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};

// Define the game board
char board[SIZE][SIZE];

// Define the player's guesses
char guesses[2];

// Define the number of guesses
int num_guesses = 0;

// Define the number of matches
int num_matches = 0;

// Initialize the game board
void init_board() {
  // Shuffle the values
  srand(time(NULL));
  for (int i = 0; i < NUM_CARDS; i++) {
    int j = rand() % NUM_CARDS;
    char temp = values[i];
    values[i] = values[j];
    values[j] = temp;
  }

  // Fill the game board
  int index = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = values[index];
      index++;
    }
  }
}

// Print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Get the player's guesses
void get_guesses() {
  printf("Enter your first guess (row, column): ");
  scanf("%d %d", &guesses[0], &guesses[1]);

  printf("Enter your second guess (row, column): ");
  scanf("%d %d", &guesses[2], &guesses[3]);
}

// Check if the guesses match
int check_guesses() {
  // Check if the guesses are valid
  if (guesses[0] < 1 || guesses[0] > SIZE || guesses[1] < 1 || guesses[1] > SIZE ||
      guesses[2] < 1 || guesses[2] > SIZE || guesses[3] < 1 || guesses[3] > SIZE) {
    printf("Invalid guesses. Please try again.\n");
    return 0;
  }

  // Check if the guesses match
  if (board[guesses[0] - 1][guesses[1] - 1] == board[guesses[2] - 1][guesses[3] - 1]) {
    printf("Match!\n");
    return 1;
  } else {
    printf("No match.\n");
    return 0;
  }
}

// Update the game board
void update_board() {
  // Hide the matched cards
  board[guesses[0] - 1][guesses[1] - 1] = '*';
  board[guesses[2] - 1][guesses[3] - 1] = '*';
}

// Check if the game is over
int check_game_over() {
  // Check if all the cards have been matched
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] != '*') {
        return 0;
      }
    }
  }

  // The game is over
  return 1;
}

// Play the game
void play_game() {
  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Get the player's guesses
  get_guesses();

  // Check if the guesses match
  int match = check_guesses();

  // Update the game board
  update_board();

  // Check if the game is over
  int game_over = check_game_over();

  // Print the game board
  print_board();

  // Increment the number of guesses
  num_guesses++;

  // Increment the number of matches
  if (match) {
    num_matches++;
  }

  // Check if the game is over
  if (game_over) {
    printf("Game over! You matched all the cards in %d guesses with %d matches!\n", num_guesses, num_matches);
  } else {
    // Continue playing the game
    play_game();
  }
}

// Main function
int main() {
  // Play the game
  play_game();

  return 0;
}