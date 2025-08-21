//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'w'
#define BLACK 'b'
#define EMPTY 'e'

typedef struct {
  char color;
  char king;
} piece;

typedef struct {
  piece board[BOARD_SIZE][BOARD_SIZE];
  int white_count;
  int black_count;
} board;

void print_board(board* b) {
  printf("   a b c d e f g h\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", b->board[i][j].color);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the board
  board b;
  memset(&b, 0, sizeof(board));
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          b.board[i][j].color = BLACK;
          b.black_count++;
        } else if (i > 4) {
          b.board[i][j].color = WHITE;
          b.white_count++;
        }
      }
    }
  }

  // Print the initial board
  print_board(&b);

  // Get the player's move
  while (b.white_count > 0 && b.black_count > 0) {
    char from[3], to[3];
    printf("Enter your move (e.g. a2 b3): ");
    scanf("%s %s", from, to);

    // Parse the move
    int from_row = from[1] - '1';
    int from_col = from[0] - 'a';
    int to_row = to[1] - '1';
    int to_col = to[0] - 'a';

    // Validate the move
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
      printf("Invalid move. Please try again.\n");
      continue;
    }
    if (b.board[from_row][from_col].color == EMPTY) {
      printf("There is no piece at the from location. Please try again.\n");
      continue;
    }
    if (b.board[from_row][from_col].color != b.board[to_row][to_col].color) {
      printf("You can only move your own pieces. Please try again.\n");
      continue;
    }

    // Make the move
    b.board[to_row][to_col] = b.board[from_row][from_col];
    b.board[from_row][from_col].color = EMPTY;

    // Check if the piece became a king
    if (to_row == 0 && b.board[to_row][to_col].color == WHITE) {
      b.board[to_row][to_col].king = 1;
    } else if (to_row == 7 && b.board[to_row][to_col].color == BLACK) {
      b.board[to_row][to_col].king = 1;
    }

    // Check if the opponent has any legal moves
    int has_legal_moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (b.board[i][j].color == b.board[to_row][to_col].color && can_move(&b, i, j)) {
          has_legal_moves = 1;
          break;
        }
      }
    }

    // If the opponent has no legal moves, they lose
    if (!has_legal_moves) {
      if (b.board[to_row][to_col].color == WHITE) {
        printf("White wins!\n");
      } else {
        printf("Black wins!\n");
      }
      break;
    }

    // Print the updated board
    print_board(&b);
  }

  return 0;
}

int can_move(board* b, int row, int col) {
  // Check if the piece is a king
  int is_king = b->board[row][col].king;

  // Check if the piece can move forward
  if (b->board[row][col].color == WHITE) {
    if (row > 0 && b->board[row - 1][col].color == EMPTY) {
      return 1;
    }
    if (is_king && row > 0 && col > 0 && b->board[row - 1][col - 1].color == EMPTY) {
      return 1;
    }
    if (is_king && row > 0 && col < BOARD_SIZE - 1 && b->board[row - 1][col + 1].color == EMPTY) {
      return 1;
    }
  } else if (b->board[row][col].color == BLACK) {
    if (row < BOARD_SIZE - 1 && b->board[row + 1][col].color == EMPTY) {
      return 1;
    }
    if (is_king && row < BOARD_SIZE - 1 && col > 0 && b->board[row + 1][col - 1].color == EMPTY) {
      return 1;
    }
    if (is_king && row < BOARD_SIZE - 1 && col < BOARD_SIZE - 1 && b->board[row + 1][col + 1].color == EMPTY) {
      return 1;
    }
  }

  // Check if the piece can capture an opponent's piece
  if (b->board[row][col].color == WHITE) {
    if (row > 1 && col > 0 && b->board[row - 1][col - 1].color == BLACK && b->board[row - 2][col - 2].color == EMPTY) {
      return 1;
    }
    if (row > 1 && col < BOARD_SIZE - 1 && b->board[row - 1][col + 1].color == BLACK && b->board[row - 2][col + 2].color == EMPTY) {
      return 1;
    }
  } else if (b->board[row][col].color == BLACK) {
    if (row < BOARD_SIZE - 2 && col > 0 && b->board[row + 1][col - 1].color == WHITE && b->board[row + 2][col - 2].color == EMPTY) {
      return 1;
    }
    if (row < BOARD_SIZE - 2 && col < BOARD_SIZE - 1 && b->board[row + 1][col + 1].color == WHITE && b->board[row + 2][col + 2].color == EMPTY) {
      return 1;
    }
  }

  // If the piece cannot move or capture, return 0
  return 0;
}