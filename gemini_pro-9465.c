//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the constants for the game
#define BOARD_SIZE 4
#define NUM_PAIRS 8
#define NUM_ATTEMPTS 10

// Define the structure for a card
typedef struct {
  int value;
  int is_revealed;
} Card;

// Define the structure for the game board
typedef struct {
  Card cards[BOARD_SIZE][BOARD_SIZE];
} GameBoard;

// Initialize the game board
void initialize_board(GameBoard *board) {
  // Create a deck of cards
  int deck[NUM_PAIRS * 2];
  for (int i = 0; i < NUM_PAIRS; i++) {
    deck[i * 2] = i;
    deck[i * 2 + 1] = i;
  }

  // Shuffle the deck
  srand(time(NULL));
  for (int i = 0; i < NUM_PAIRS * 2; i++) {
    int r = rand() % (NUM_PAIRS * 2);
    int temp = deck[i];
    deck[i] = deck[r];
    deck[r] = temp;
  }

  // Place the cards on the board
  int index = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->cards[i][j].value = deck[index++];
      board->cards[i][j].is_revealed = 0;
    }
  }
}

// Print the game board
void print_board(GameBoard *board) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->cards[i][j].is_revealed) {
        printf("%d ", board->cards[i][j].value + 1);
      } else {
        printf("X ");
      }
    }
    printf("\n");
  }
}

// Get the user's input
void get_input(int *row, int *col) {
  printf("Enter the row and column of the card you want to reveal (e.g. 1 2): ");
  scanf("%d %d", row, col);
  *row = *row - 1; // Adjust the row index for zero-based indexing
  *col = *col - 1; // Adjust the column index for zero-based indexing
}

// Check if the two cards match
int check_match(Card *card1, Card *card2) {
  return card1->value == card2->value;
}

// Play the game
void play_game(GameBoard *board) {
  int attempts = NUM_ATTEMPTS;
  int matches = 0;
  int first_card_row, first_card_col, second_card_row, second_card_col;

  while (attempts > 0 && matches < NUM_PAIRS) {
    print_board(board);

    // Get the user's input
    get_input(&first_card_row, &first_card_col);

    // Check if the card is already revealed
    if (board->cards[first_card_row][first_card_col].is_revealed) {
      printf("That card is already revealed!\n");
      continue;
    }

    // Reveal the first card
    board->cards[first_card_row][first_card_col].is_revealed = 1;

    // Get the user's input
    get_input(&second_card_row, &second_card_col);

    // Check if the card is already revealed
    if (board->cards[second_card_row][second_card_col].is_revealed) {
      printf("That card is already revealed!\n");
      continue;
    }

    // Reveal the second card
    board->cards[second_card_row][second_card_col].is_revealed = 1;

    // Check if the two cards match
    if (check_match(&board->cards[first_card_row][first_card_col], &board->cards[second_card_row][second_card_col])) {
      matches++;
      printf("Match!\n");
    } else {
      printf("No match.\n");
      attempts--;
    }
  }

  // Print the final message
  if (matches == NUM_PAIRS) {
    printf("Congratulations! You found all the pairs.\n");
  } else {
    printf("Game over. You ran out of attempts.\n");
  }
}

// Main function
int main() {
  // Create a new game board
  GameBoard board;

  // Initialize the game board
  initialize_board(&board);

  // Play the game
  play_game(&board);

  return 0;
}