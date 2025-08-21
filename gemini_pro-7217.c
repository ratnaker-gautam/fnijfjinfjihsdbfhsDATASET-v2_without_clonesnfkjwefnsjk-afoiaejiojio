//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define BOARD_WIDTH 4
#define BOARD_HEIGHT 4

// Number of cards to match
#define NUM_CARDS 8

// Card states
#define CARD_HIDDEN 0
#define CARD_SHOWN 1
#define CARD_MATCHED 2

// Card symbols
char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};

// Game board
int board[BOARD_WIDTH][BOARD_HEIGHT];

// Player's guesses
int guesses[2];
int numGuesses = 0;

// Initialize the game board
void initBoard() {
  // Initialize random number generator
  srand(time(NULL));

  // Shuffle the symbols
  for (int i = 0; i < NUM_CARDS; i++) {
    int j = rand() % NUM_CARDS;
    char temp = symbols[i];
    symbols[i] = symbols[j];
    symbols[j] = temp;
  }

  // Place the symbols on the board
  int index = 0;
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      board[i][j] = symbols[index++];
    }
  }
}

// Print the game board
void printBoard() {
  printf("  ");
  for (int i = 0; i < BOARD_WIDTH; i++) {
    printf("%2d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_HEIGHT; i++) {
    printf("%2d ", i + 1);
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j] == CARD_HIDDEN) {
        printf("## ");
      } else if (board[i][j] == CARD_SHOWN) {
        printf("%2c ", symbols[board[i][j]]);
      } else {
        printf("  "); // CARD_MATCHED
      }
    }
    printf("\n");
  }
}

// Get player's guess
void getGuess(int *guess) {
  int row, col;

  printf("Enter row and column of the card you want to flip (e.g. 1 2): ");
  scanf("%d %d", &row, &col);

  // Convert to 0-based index
  row--;
  col--;

  // Check if the guess is valid
  if (row < 0 || row >= BOARD_HEIGHT || col < 0 || col >= BOARD_WIDTH ||
      board[row][col] == CARD_MATCHED) {
    printf("Invalid guess. Please enter a valid row and column.\n");
    getGuess(guess);
  }

  guess[0] = row;
  guess[1] = col;
}

// Flip a card
void flipCard(int row, int col) {
  if (board[row][col] == CARD_HIDDEN) {
    board[row][col] = CARD_SHOWN;
    numGuesses++;
  }
}

// Check if two cards match
int cardsMatch(int r1, int c1, int r2, int c2) {
  return board[r1][c1] == board[r2][c2];
}

// Check if the game is over
int isGameOver() {
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      if (board[i][j] == CARD_HIDDEN) {
        return 0;
      }
    }
  }
  return 1;
}

// Main game loop
int main() {
  initBoard();

  while (!isGameOver()) {
    printBoard();

    getGuess(guesses);
    flipCard(guesses[0], guesses[1]);

    if (numGuesses % 2 == 0) {
      if (cardsMatch(guesses[0], guesses[1], guesses[2], guesses[3])) {
        board[guesses[0]][guesses[1]] = CARD_MATCHED;
        board[guesses[2]][guesses[3]] = CARD_MATCHED;
      } else {
        board[guesses[0]][guesses[1]] = CARD_HIDDEN;
        board[guesses[2]][guesses[3]] = CARD_HIDDEN;
      }
    }
  }

  printBoard();
  printf("Congratulations! You won the game in %d guesses.\n", numGuesses);

  return 0;
}