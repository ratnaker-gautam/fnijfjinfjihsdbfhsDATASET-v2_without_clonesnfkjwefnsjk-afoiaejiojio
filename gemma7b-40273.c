//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: realistic
#include <stdlib.h>
#include <time.h>

int main() {
  system("clear");
  int board[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
  int player = 1;
  int game_state = 0;
  char symbol = 'X';

  // Seed the random number generator
  srand(time(NULL));

  // Game loop
  while (game_state == 0) {
    // Get the player's move
    int move = rand() % 9;

    // If the move is valid and the space is empty, make the move
    if (board[move] == 0) {
      board[move] = player;
      symbol = (player == 1) ? 'X' : 'O';
      player *= -1;
    }

    // Check if the player has won or if the game is a draw
    game_state = check_game_state(board);
  }

  // Print the game results
  system("clear");
  print_board(board);
  printf("Game over! The winner is: %c", symbol);

  return 0;
}

int check_game_state(int board[]) {
  // Check for a winner
  for (int i = 0; i < 9; i++) {
    // Check if the space is empty
    if (board[i] == 0) {
      return 0;
    }

    // Check if the player has won horizontally
    if (board[i] == board[i + 1] && board[i] == board[i + 2] && board[i] == board[i + 3]) {
      return board[i];
    }

    // Check if the player has won vertically
    if (board[i] == board[i + 3] && board[i] == board[i + 6] && board[i] == board[i + 9]) {
      return board[i];
    }

    // Check if the player has won diagonally
    if (board[i] == board[i + 4] && board[i] == board[i + 8] && board[i] == board[i + 12]) {
      return board[i];
    }
  }

  // If there is no winner, the game is a draw
  return -1;
}

void print_board(int board[]) {
  for (int i = 0; i < 9; i++) {
    printf("%c ", board[i] == 0 ? ' ' : board[i] == 1 ? 'X' : 'O');
  }

  printf("\n");
}