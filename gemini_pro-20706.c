//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board size
#define BOARD_SIZE 4

// Number of cards
#define NUM_CARDS (BOARD_SIZE * BOARD_SIZE)

// Card states
#define CARD_HIDDEN 0
#define CARD_VISIBLE 1
#define CARD_MATCHED 2

// Card symbols
char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

// Game state
int board[BOARD_SIZE][BOARD_SIZE];
int num_matched_cards = 0;

// Function to initialize the game board
void init_board() {
  // Seed the random number generator
  srand(time(NULL));

  // Shuffle the symbols
  for (int i = 0; i < NUM_CARDS; i++) {
    int j = rand() % NUM_CARDS;
    char temp = symbols[i];
    symbols[i] = symbols[j];
    symbols[j] = temp;
  }

  // Create the game board
  int index = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = symbols[index];
      index++;
    }
  }
}

// Function to print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == CARD_HIDDEN) {
        printf("## ");
      } else if (board[i][j] == CARD_VISIBLE) {
        printf("%c  ", board[i][j]);
      } else if (board[i][j] == CARD_MATCHED) {
        printf("  ");
      }
    }
    printf("\n");
  }
}

// Function to get the card state at the given coordinates
int get_card_state(int x, int y) {
  return board[x][y];
}

// Function to set the card state at the given coordinates
void set_card_state(int x, int y, int state) {
  board[x][y] = state;
}

// Function to check if the game is over
int is_game_over() {
  return num_matched_cards == NUM_CARDS / 2;
}

// Function to play the game
void play_game() {
  int x1, y1, x2, y2;

  while (!is_game_over()) {
    // Get the first card coordinates
    printf("Enter the coordinates of the first card (row, column): ");
    scanf("%d %d", &x1, &y1);

    // Check if the coordinates are valid
    if (x1 < 1 || x1 > BOARD_SIZE || y1 < 1 || y1 > BOARD_SIZE || get_card_state(x1 - 1, y1 - 1) == CARD_MATCHED) {
      printf("Invalid coordinates. Please try again.\n");
      continue;
    }

    // Flip the first card
    set_card_state(x1 - 1, y1 - 1, CARD_VISIBLE);

    // Print the board
    print_board();

    // Get the second card coordinates
    printf("Enter the coordinates of the second card (row, column): ");
    scanf("%d %d", &x2, &y2);

    // Check if the coordinates are valid
    if (x2 < 1 || x2 > BOARD_SIZE || y2 < 1 || y2 > BOARD_SIZE || get_card_state(x2 - 1, y2 - 1) == CARD_MATCHED) {
      printf("Invalid coordinates. Please try again.\n");
      continue;
    }

    // Flip the second card
    set_card_state(x2 - 1, y2 - 1, CARD_VISIBLE);

    // Print the board
    print_board();

    // Check if the cards match
    if (board[x1 - 1][y1 - 1] == board[x2 - 1][y2 - 1]) {
      // Cards match. Set them to MATCHED
      set_card_state(x1 - 1, y1 - 1, CARD_MATCHED);
      set_card_state(x2 - 1, y2 - 1, CARD_MATCHED);
      num_matched_cards++;
    } else {
      // Cards do not match. Flip them back over
      set_card_state(x1 - 1, y1 - 1, CARD_HIDDEN);
      set_card_state(x2 - 1, y2 - 1, CARD_HIDDEN);
    }
  }
}

// Main function
int main() {
  // Initialize the game board
  init_board();

  // Play the game
  play_game();

  // Print the final board
  print_board();

  // Congratulate the player
  printf("Congratulations! You won the game.\n");

  return 0;
}