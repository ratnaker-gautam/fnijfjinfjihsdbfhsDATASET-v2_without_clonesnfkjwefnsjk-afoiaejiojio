//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLUMNS 7

// Initialize the game board
char board[ROWS][COLUMNS];

// Initialize the game state
int current_player = 1;  // 1 = Player 1, 2 = Player 2
int game_over = 0;     // 0 = Game in progress, 1 = Game over

// Function to print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < COLUMNS; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < ROWS; i++) {
    printf("%d ", i);
    for (int j = 0; j < COLUMNS; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }

  printf("\n");
}

// Function to check if the game is over
int check_game_over() {
  // Check for a win in any of the rows
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
        return 1;
      }
    }
  }

  // Check for a win in any of the columns
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
        return 1;
      }
    }
  }

  // Check for a win in any of the diagonals
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLUMNS - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
        return 1;
      }
    }
  }

  // Check for a tie
  int tie = 1;
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      if (board[i][j] == ' ') {
        tie = 0;
        break;
      }
    }
  }

  if (tie) {
    return 2;
  }

  return 0;
}

// Function to get the player's move
int get_move(int player) {
  int move;

  do {
    printf("Player %d, enter your move (0-%d): ", player, COLUMNS - 1);
    scanf("%d", &move);
  } while (move < 0 || move >= COLUMNS || board[0][move] != ' ');

  return move;
}

// Function to drop a player's piece into the board
void drop_piece(int player, int move) {
  for (int i = ROWS - 1; i >= 0; i--) {
    if (board[i][move] == ' ') {
      board[i][move] = (player == 1) ? 'X' : 'O';
      break;
    }
  }
}

// Function to play the game
void play_game() {
  while (!game_over) {
    print_board();

    int move = get_move(current_player);

    drop_piece(current_player, move);

    game_over = check_game_over();

    current_player = (current_player == 1) ? 2 : 1;
  }
}

// Function to main()
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      board[i][j] = ' ';
    }
  }

  // Play the game
  play_game();

  // Print the game board
  print_board();

  // Declare the winner
  if (game_over == 1) {
    printf("Player %d wins!\n", current_player);
  } else {
    printf("Tie game!\n");
  }

  return 0;
}