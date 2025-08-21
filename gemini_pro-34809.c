//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Represents a checker piece
typedef struct {
  int row;
  int col;
  int color; // 0 for black, 1 for red
  int king; // 0 for regular piece, 1 for king
} CheckerPiece;

// Represents the checkers board
typedef struct {
  CheckerPiece board[BOARD_SIZE][BOARD_SIZE];
} CheckerBoard;

// Initialize the checkers board
void init_board(CheckerBoard *board) {
  // Set all squares to empty
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->board[i][j].row = i;
      board->board[i][j].col = j;
      board->board[i][j].color = -1;
      board->board[i][j].king = 0;
    }
  }

  // Place the black pieces
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 1) {
        board->board[i][j].color = 0;
      }
    }
  }

  // Place the red pieces
  for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 1) {
        board->board[i][j].color = 1;
      }
    }
  }
}

// Print the checkers board
void print_board(CheckerBoard *board) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->board[i][j].color == -1) {
        printf("  ");
      } else if (board->board[i][j].color == 0) {
        printf("B ");
      } else if (board->board[i][j].color == 1) {
        printf("R ");
      }
    }
    printf("\n");
  }
}

// Get the possible moves for a given piece
int get_moves(CheckerBoard *board, CheckerPiece piece, int *moves) {
  int num_moves = 0;

  // Check if the piece is a king
  if (piece.king) {
    // Kings can move in any direction
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        if (i == 0 && j == 0) {
          continue;
        }

        int row = piece.row + i;
        int col = piece.col + j;

        while (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
          if (board->board[row][col].color == -1) {
            moves[num_moves++] = row * BOARD_SIZE + col;
          } else {
            break;
          }

          row += i;
          col += j;
        }
      }
    }
  } else {
    // Regular pieces can only move forward
    int direction = piece.color == 0 ? -1 : 1;

    for (int i = 1; i <= 2; i++) {
      int row = piece.row + direction * i;
      int col = piece.col + i;

      if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        if (board->board[row][col].color == -1) {
          moves[num_moves++] = row * BOARD_SIZE + col;
        } else {
          break;
        }
      }

      col = piece.col - i;

      if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        if (board->board[row][col].color == -1) {
          moves[num_moves++] = row * BOARD_SIZE + col;
        } else {
          break;
        }
      }
    }
  }

  return num_moves;
}

// Make a move
void make_move(CheckerBoard *board, CheckerPiece piece, int move) {
  int row = move / BOARD_SIZE;
  int col = move % BOARD_SIZE;

  board->board[piece.row][piece.col].color = -1;
  board->board[row][col].color = piece.color;
  board->board[row][col].king = piece.king;

  // If the piece reached the opposite side of the board, make it a king
  if ((piece.color == 0 && row == BOARD_SIZE - 1) ||
      (piece.color == 1 && row == 0)) {
    board->board[row][col].king = 1;
  }
}

// Check if the game is over
int is_game_over(CheckerBoard *board) {
  int black_count = 0;
  int red_count = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->board[i][j].color == 0) {
        black_count++;
      } else if (board->board[i][j].color == 1) {
        red_count++;
      }
    }
  }

  return black_count == 0 || red_count == 0;
}

// Play the game
void play_game() {
  CheckerBoard board;
  init_board(&board);

  int player = 0; // 0 for black, 1 for red

  while (!is_game_over(&board)) {
    // Get the player's move
    int moves[100];
    int num_moves = get_moves(&board, board.board[player][0], moves);

    printf("Possible moves for player %d:\n", player);
    for (int i = 0; i < num_moves; i++) {
      printf("%d ", moves[i]);
    }
    printf("\n");

    int move;
    printf("Enter your move: ");
    scanf("%d", &move);

    // Make the move
    make_move(&board, board.board[player][0], move);

    // Switch to the other player
    player = 1 - player;
  }

  // Print the final board
  print_board(&board);

  // Declare the winner
  if (player == 0) {
    printf("Black wins!\n");
  } else {
    printf("Red wins!\n");
  }
}

// Main function
int main() {
  play_game();

  return 0;
}