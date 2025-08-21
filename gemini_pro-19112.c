//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
char board[3][3];

// Define the player symbols
char player1_symbol = 'X';
char player2_symbol = 'O';

// Define the game state
enum game_state {
  IN_PROGRESS,
  PLAYER1_WINS,
  PLAYER2_WINS,
  DRAW
};

// Initialize the game board
void init_board() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Get the player's move
int get_player_move(char player_symbol) {
  int row, col;
  printf("Player %c's turn. Enter row and column (1-3): ", player_symbol);
  scanf("%d %d", &row, &col);
  return (row - 1) * 3 + (col - 1);
}

// Check if the move is valid
int is_valid_move(int move) {
  int row = move / 3;
  int col = move % 3;
  return board[row][col] == ' ';
}

// Place the player's symbol on the board
void place_symbol(int move, char player_symbol) {
  int row = move / 3;
  int col = move % 3;
  board[row][col] = player_symbol;
}

// Check if there is a winner
enum game_state check_winner() {
  // Check rows
  for (int i = 0; i < 3; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == player1_symbol ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check columns
  for (int j = 0; j < 3; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j] == player1_symbol ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check diagonals
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == player1_symbol ? PLAYER1_WINS : PLAYER2_WINS;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == player1_symbol ? PLAYER1_WINS : PLAYER2_WINS;
  }

  // Check for a draw
  int empty_cells = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        empty_cells++;
      }
    }
  }
  if (empty_cells == 0) {
    return DRAW;
  }

  // No winner yet
  return IN_PROGRESS;
}

// Play the game
void play_game() {
  int move;
  enum game_state state;

  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Loop until there is a winner or a draw
  while (state == IN_PROGRESS) {
    // Get the player 1's move
    move = get_player_move(player1_symbol);

    // Check if the move is valid
    while (!is_valid_move(move)) {
      printf("Invalid move. Try again: ");
      move = get_player_move(player1_symbol);
    }

    // Place the player 1's symbol on the board
    place_symbol(move, player1_symbol);

    // Print the game board
    print_board();

    // Check if there is a winner
    state = check_winner();

    // If there is no winner, get the player 2's move
    if (state == IN_PROGRESS) {
      // Get the player 2's move
      move = get_player_move(player2_symbol);

      // Check if the move is valid
      while (!is_valid_move(move)) {
        printf("Invalid move. Try again: ");
        move = get_player_move(player2_symbol);
      }

      // Place the player 2's symbol on the board
      place_symbol(move, player2_symbol);

      // Print the game board
      print_board();

      // Check if there is a winner
      state = check_winner();
    }
  }

  // Print the game result
  switch (state) {
  case PLAYER1_WINS:
    printf("Player 1 wins!\n");
    break;
  case PLAYER2_WINS:
    printf("Player 2 wins!\n");
    break;
  case DRAW:
    printf("Draw!\n");
    break;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}