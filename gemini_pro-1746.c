//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board size
#define SIZE 8

// Piece types
#define EMPTY 0
#define WHITE 1
#define BLACK 2

// Direction vectors
int dx[] = {-1, -1, -1, 0, 1, 1, 1, 0};
int dy[] = {-1, 0, 1, 1, 1, 0, -1, -1};

// Board representation
int board[SIZE][SIZE];

// Initialize the board
void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Place the starting pieces
  board[3][3] = WHITE;
  board[4][4] = WHITE;
  board[3][4] = BLACK;
  board[4][3] = BLACK;
}

// Print the board
void print_board() {
  printf("  ");
  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf("· ");
          break;
        case WHITE:
          printf("W ");
          break;
        case BLACK:
          printf("B ");
          break;
      }
    }
    printf("\n");
  }
}

// Get the valid moves for a given piece
int get_valid_moves(int x, int y, int color, int moves[][2]) {
  int count = 0;

  for (int i = 0; i < 8; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    while (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
      if (board[nx][ny] == EMPTY) {
        moves[count][0] = nx;
        moves[count][1] = ny;
        count++;
      } else if (board[nx][ny] != color) {
        break;
      }
      nx += dx[i];
      ny += dy[i];
    }
  }

  return count;
}

// Get the best move for a given player
int get_best_move(int color, int moves[][2], int num_moves) {
  int best_score = -10000;
  int best_move = -1;

  for (int i = 0; i < num_moves; i++) {
    int x = moves[i][0];
    int y = moves[i][1];

    // Make the move
    board[x][y] = color;

    // Evaluate the board
    int score = evaluate_board(color);

    // Undo the move
    board[x][y] = EMPTY;

    // Update the best move
    if (score > best_score) {
      best_score = score;
      best_move = i;
    }
  }

  return best_move;
}

// Evaluate the board
int evaluate_board(int color) {
  int score = 0;

  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == color) {
        score++;
      } else if (board[i][j] != EMPTY) {
        score--;
      }
    }
  }

  return score;
}

// Main function
int main() {
  // Initialize the board
  init_board();

  // Print the board
  print_board();

  // Loop until the game is over
  while (1) {
    // Get the valid moves for the white player
    int white_moves[SIZE * SIZE][2];
    int num_white_moves = get_valid_moves(0, 0, WHITE, white_moves);

    // Get the best move for the white player
    int best_white_move = get_best_move(WHITE, white_moves, num_white_moves);

    // Make the move
    board[white_moves[best_white_move][0]][white_moves[best_white_move][1]] = WHITE;

    // Print the board
    print_board();

    // Check if the game is over
    if (num_white_moves == 0) {
      printf("Black wins!\n");
      break;
    }

    // Get the valid moves for the black player
    int black_moves[SIZE * SIZE][2];
    int num_black_moves = get_valid_moves(0, 0, BLACK, black_moves);

    // Get the best move for the black player
    int best_black_move = get_best_move(BLACK, black_moves, num_black_moves);

    // Make the move
    board[black_moves[best_black_move][0]][black_moves[best_black_move][1]] = BLACK;

    // Print the board
    print_board();

    // Check if the game is over
    if (num_black_moves == 0) {
      printf("White wins!\n");
      break;
    }
  }

  return 0;
}