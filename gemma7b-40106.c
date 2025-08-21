//Gemma-7B DATASET v1.0 Category: Table Game ; Style: Alan Turing
#include <stdio.h>

void play_game() {
  int board[6] = {0, 0, 0, 0, 0, 0};
  int player_1_turn = 1;
  int game_over = 0;

  // Game loop
  while (!game_over) {
    // Get the player's move
    int move = get_move();

    // Validate the move
    if (move < 0 || move >= 6) {
      printf("Invalid move.\n");
      continue;
    }

    // Place the piece on the board
    board[move] = player_1_turn;

    // Check if the game is over
    game_over = check_game_over(board);

    // Switch turns
    player_1_turn *= -1;
  }

  // Print the winner or draw
  print_winner(board);
}

int get_move() {
  int move;
  printf("Enter your move (0-5): ");
  scanf("%d", &move);
  return move;
}

int check_game_over(int *board) {
  // Check for a winner
  for (int i = 0; i < 6; i++) {
    if (board[i] == board[0] && board[i] != 0) {
      return 1;
    }
  }

  // Check for a draw
  if (board[0] == board[1] && board[0] == board[2] && board[0] == board[3] && board[0] == board[4] && board[0] == board[5]) {
    return 2;
  }

  // The game is not over
  return 0;
}

void print_winner(int *board) {
  // Print the winner
  if (board[0] == board[1] && board[0] == board[2] && board[0] != 0) {
    printf("Player 1 won!\n");
  } else if (board[3] == board[4] && board[3] == board[5] && board[3] != 0) {
    printf("Player 1 won!\n");
  } else if (board[0] == board[3] && board[0] == board[6] && board[0] != 0) {
    printf("Player 1 won!\n");
  } else if (board[2] == board[4] && board[2] == board[6] && board[2] != 0) {
    printf("Player 1 won!\n");
  } else if (board[1] == board[4] && board[1] == board[6] && board[1] != 0) {
    printf("Player 1 won!\n");
  } else if (board[0] == board[1] && board[0] == board[2] && board[0] == board[3] && board[0] == board[4] && board[0] == board[5]) {
    printf("It's a draw!\n");
  }
}

int main() {
  play_game();
  return 0;
}