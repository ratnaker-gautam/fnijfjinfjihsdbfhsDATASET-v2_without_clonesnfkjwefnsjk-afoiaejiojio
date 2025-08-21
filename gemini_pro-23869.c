//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// The board is represented as a 2D array of characters.
// Each element can be either 'X', 'O', or ' '.
char board[BOARD_SIZE][BOARD_SIZE];

// The following function prints the current state of the board.
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// The following function checks if the game has been won.
// It returns 'X' if the game has been won by the player who plays with 'X',
// 'O' if the game has been won by the player who plays with 'O',
// and ' ' if the game has not been won yet.
char check_win() {
  // Check rows for win.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0];
    }
  }

  // Check columns for win.
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j];
    }
  }

  // Check diagonals for win.
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }
  if (board[2][0] != ' ' && board[2][0] == board[1][1] && board[1][1] == board[0][2]) {
    return board[2][0];
  }

  // No win yet.
  return ' ';
}

// The following function takes a move from the player.
// The player must enter a row and a column number.
void get_player_move(char *row, char *col) {
  printf("Enter row and column number (e.g. 1 2): ");
  scanf(" %c %c", row, col);
}

// The following function makes a move for the AI.
// The AI uses a simple algorithm to choose the best move.
void get_ai_move(char *row, char *col) {
  // First, check if the AI can win in the next move.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'O';
        if (check_win() == 'O') {
          *row = i + 1;
          *col = j + 1;
          board[i][j] = ' ';
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // If the AI cannot win in the next move,
  // then it checks if the player can win in the next move.
  // If so, the AI blocks the player's move.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'X';
        if (check_win() == 'X') {
          *row = i + 1;
          *col = j + 1;
          board[i][j] = ' ';
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // If the AI cannot win or block the player in the next move,
  // then it chooses a random move.
  while (1) {
    *row = rand() % BOARD_SIZE + 1;
    *col = rand() % BOARD_SIZE + 1;
    if (board[*row - 1][*col - 1] == ' ') {
      break;
    }
  }
}

// The following function plays a game of Tic Tac Toe.
void play_game() {
  // Initialize the board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Let the player make the first move.
  char row, col;
  get_player_move(&row, &col);
  board[row - 1][col - 1] = 'X';

  // Play the game until someone wins or there is a draw.
  while (1) {
    // Print the board.
    print_board();

    // Check if the player has won.
    char winner = check_win();
    if (winner == 'X') {
      printf("You win!\n");
      break;
    }

    // Get the AI's move.
    get_ai_move(&row, &col);
    board[row - 1][col - 1] = 'O';

    // Check if the AI has won.
    winner = check_win();
    if (winner == 'O') {
      printf("AI wins!\n");
      break;
    }

    // If there is no winner yet, let the player make the next move.
    get_player_move(&row, &col);
    board[row - 1][col - 1] = 'X';
  }
}

// The following function is the entry point of the program.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Play the game.
  play_game();

  return 0;
}