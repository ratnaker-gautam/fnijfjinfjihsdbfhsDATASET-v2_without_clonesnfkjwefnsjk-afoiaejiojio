//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// The board is represented as a 3x3 array of characters.
char board[3][3];

// The player's symbol is 'X'.
char player_symbol = 'X';

// The computer's symbol is 'O'.
char computer_symbol = 'O';

// The game is won when three of the same symbol are in a row, column, or diagonal.
int game_over = 0;

// The player's turn is first.
int player_turn = 1;

// Function to print the board.
void print_board() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the game is over.
int check_game_over() {
  // Check for a win in a row.
  for (int i = 0; i < 3; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return 1;
    }
  }

  // Check for a win in a column.
  for (int i = 0; i < 3; i++) {
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
      return 1;
    }
  }

  // Check for a win in a diagonal.
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return 1;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return 1;
  }

  // Check for a tie.
  int tie = 1;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        tie = 0;
      }
    }
  }
  if (tie) {
    return 2;
  }

  return 0;
}

// Function to get the player's move.
void get_player_move() {
  int x, y;
  printf("Enter your move (row, column): ");
  scanf("%d %d", &x, &y);

  // Check if the move is valid.
  if (x < 0 || x > 2 || y < 0 || y > 2 || board[x][y] != ' ') {
    printf("Invalid move. Try again.\n");
    get_player_move();
  } else {
    // Place the player's symbol on the board.
    board[x][y] = player_symbol;

    // Check if the game is over.
    game_over = check_game_over();

    // If the game is not over, it is the computer's turn.
    if (!game_over) {
      get_computer_move();
    }
  }
}

// Function to get the computer's move.
void get_computer_move() {
  // Check if the computer can win in one move.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = computer_symbol;
        if (check_game_over() == 1) {
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Check if the player can win in one move.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = player_symbol;
        if (check_game_over() == 1) {
          board[i][j] = computer_symbol;
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Place the computer's symbol in the center of the board if it is empty.
  if (board[1][1] == ' ') {
    board[1][1] = computer_symbol;
    return;
  }

  // Place the computer's symbol in a corner if it is empty.
  for (int i = 0; i < 3; i += 2) {
    for (int j = 0; j < 3; j += 2) {
      if (board[i][j] == ' ') {
        board[i][j] = computer_symbol;
        return;
      }
    }
  }

  // Place the computer's symbol in a side if it is empty.
  for (int i = 0; i < 3; i++) {
    for (int j = 1; j < 3; j += 2) {
      if (board[i][j] == ' ') {
        board[i][j] = computer_symbol;
        return;
      }
    }
  }
}

// Function to main the game.
int main() {
  // Initialize the board.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }

  // Print the welcome message.
  printf("Welcome to Tic Tac Toe!\n");

  // Play the game until it is over.
  while (!game_over) {
    // Print the board.
    print_board();

    // Get the player's move.
    if (player_turn) {
      get_player_move();
    }

    // Get the computer's move.
    else {
      get_computer_move();
    }

    // Switch turns.
    player_turn = !player_turn;
  }

  // Print the game over message.
  if (game_over == 1) {
    if (player_turn) {
      printf("Congratulations! You win!\n");
    } else {
      printf("Sorry, you lose!\n");
    }
  } else {
    printf("Tie game!\n");
  }

  return 0;
}