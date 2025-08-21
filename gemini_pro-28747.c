//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 8
#define HEIGHT 8
#define MIN_WIN_STREAK 3

int board[WIDTH][HEIGHT];
int player_turn;

void print_board() {
  printf("\n");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d ", board[j][i]);
    }
    printf("\n");
  }
  printf("\n");
}

int check_win(int player) {
  // Check horizontal
  for (int i = 0; i < HEIGHT; i++) {
    int streak = 0;
    for (int j = 0; j < WIDTH; j++) {
      if (board[j][i] == player) {
        streak++;
        if (streak >= MIN_WIN_STREAK) {
          return 1;
        }
      } else {
        streak = 0;
      }
    }
  }

  // Check vertical
  for (int j = 0; j < WIDTH; j++) {
    int streak = 0;
    for (int i = 0; i < HEIGHT; i++) {
      if (board[j][i] == player) {
        streak++;
        if (streak >= MIN_WIN_STREAK) {
          return 1;
        }
      } else {
        streak = 0;
      }
    }
  }

  // Check diagonal (top-left to bottom-right)
  for (int i = 0; i < HEIGHT - MIN_WIN_STREAK + 1; i++) {
    for (int j = 0; j < WIDTH - MIN_WIN_STREAK + 1; j++) {
      int streak = 0;
      for (int k = 0; k < MIN_WIN_STREAK; k++) {
        if (board[j + k][i + k] == player) {
          streak++;
        }
      }
      if (streak >= MIN_WIN_STREAK) {
        return 1;
      }
    }
  }

  // Check diagonal (top-right to bottom-left)
  for (int i = 0; i < HEIGHT - MIN_WIN_STREAK + 1; i++) {
    for (int j = WIDTH - 1; j >= MIN_WIN_STREAK - 1; j--) {
      int streak = 0;
      for (int k = 0; k < MIN_WIN_STREAK; k++) {
        if (board[j - k][i + k] == player) {
          streak++;
        }
      }
      if (streak >= MIN_WIN_STREAK) {
        return 1;
      }
    }
  }

  return 0;
}

int main() {
  // Initialize the game board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = 0;
    }
  }

  // Randomly choose the first player
  srand(time(NULL));
  player_turn = rand() % 2 + 1;

  // Game loop
  while (1) {
    print_board();

    // Get the player's move
    int move;
    do {
      printf("Player %d, enter your move (1-%d): ", player_turn, WIDTH);
      scanf("%d", &move);
    } while (move < 1 || move > WIDTH || board[move - 1][HEIGHT - 1] != 0);

    // Place the player's piece on the board
    board[move - 1][HEIGHT - 1] = player_turn;

    // Check if the player has won
    if (check_win(player_turn)) {
      print_board();
      printf("Player %d wins!\n", player_turn);
      break;
    }

    // Switch to the other player's turn
    player_turn = 3 - player_turn;
  }

  return 0;
}