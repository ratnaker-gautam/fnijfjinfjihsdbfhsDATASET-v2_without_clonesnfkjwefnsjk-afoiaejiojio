//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the player's symbol
#define PLAYER_SYMBOL 'X'

// Define the computer's symbol
#define COMPUTER_SYMBOL 'O'

// Define the empty cell symbol
#define EMPTY_CELL_SYMBOL ' '

// Define the winning combinations
int winning_combinations[8][3] = {
  {0, 1, 2},
  {3, 4, 5},
  {6, 7, 8},
  {0, 3, 6},
  {1, 4, 7},
  {2, 5, 8},
  {0, 4, 8},
  {2, 4, 6}
};

// Function to check if a cell is empty
int is_empty(char board[BOARD_SIZE], int cell) {
  return board[cell] == EMPTY_CELL_SYMBOL;
}

// Function to check if the player has won
int has_won(char board[BOARD_SIZE], char symbol) {
  for (int i = 0; i < 8; i++) {
    if (board[winning_combinations[i][0]] == symbol &&
        board[winning_combinations[i][1]] == symbol &&
        board[winning_combinations[i][2]] == symbol) {
      return 1;
    }
  }

  return 0;
}

// Function to check if the game is a tie
int is_tie(char board[BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (is_empty(board, i)) {
      return 0;
    }
  }

  return 1;
}

// Function to print the game board
void print_board(char board[BOARD_SIZE]) {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (i % 3 == 0) {
      printf("\n");
    }

    printf(" %c |", board[i]);
  }

  printf("\n");
}

// Function to get the player's move
int get_player_move(char board[BOARD_SIZE]) {
  int move;

  while (1) {
    printf("\nEnter your move (1-9): ");
    scanf("%d", &move);

    if (move < 1 || move > 9 || !is_empty(board, move - 1)) {
      printf("Invalid move. Please try again.\n");
    } else {
      break;
    }
  }

  return move - 1;
}

// Function to get the computer's move
int get_computer_move(char board[BOARD_SIZE]) {
  int move;

  // Check if the computer can win in the next move
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (is_empty(board, i)) {
      board[i] = COMPUTER_SYMBOL;

      if (has_won(board, COMPUTER_SYMBOL)) {
        move = i;
        break;
      }

      board[i] = EMPTY_CELL_SYMBOL;
    }
  }

  // Check if the player can win in the next move
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (is_empty(board, i)) {
      board[i] = PLAYER_SYMBOL;

      if (has_won(board, PLAYER_SYMBOL)) {
        move = i;
        break;
      }

      board[i] = EMPTY_CELL_SYMBOL;
    }
  }

  // If the computer or the player cannot win in the next move,
  // choose a random move
  if (move == -1) {
    while (1) {
      move = rand() % BOARD_SIZE;

      if (is_empty(board, move)) {
        break;
      }
    }
  }

  return move;
}

// Function to play the game
void play_game() {
  char board[BOARD_SIZE];

  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[i] = EMPTY_CELL_SYMBOL;
  }

  // Set the current player to the player
  int current_player = 0;

  // Play the game until there is a winner or a tie
  while (1) {
    // Get the current player's move
    int move;

    if (current_player == 0) {
      move = get_player_move(board);
    } else {
      move = get_computer_move(board);
    }

    // Place the player's symbol on the board
    board[move] = current_player == 0 ? PLAYER_SYMBOL : COMPUTER_SYMBOL;

    // Print the game board
    print_board(board);

    // Check if the current player has won
    if (has_won(board, current_player == 0 ? PLAYER_SYMBOL : COMPUTER_SYMBOL)) {
      printf("Player %d has won!\n", current_player + 1);
      break;
    }

    // Check if the game is a tie
    if (is_tie(board)) {
      printf("Tie game!\n");
      break;
    }

    // Switch the current player
    current_player = (current_player + 1) % 2;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}