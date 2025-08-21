//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2
#define KING 4

struct piece {
  int color;
  int king;
};

struct board {
  struct piece pieces[BOARD_SIZE][BOARD_SIZE];
};

void print_board(struct board *board) {
  printf("  a b c d e f g h\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->pieces[i][j].color == BLACK) {
        printf("B");
      } else if (board->pieces[i][j].color == WHITE) {
        printf("W");
      } else if (board->pieces[i][j].color == KING) {
        printf("K");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int is_valid_move(struct board *board, int from_row, int from_col, int to_row, int to_col) {
  if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE) {
    return 0;
  }
  if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
    return 0;
  }
  if (board->pieces[from_row][from_col].color == 0) {
    return 0;
  }
  if (board->pieces[to_row][to_col].color != 0) {
    return 0;
  }
  if (board->pieces[from_row][from_col].color == BLACK) {
    if (to_row < from_row) {
      return 0;
    }
  } else if (board->pieces[from_row][from_col].color == WHITE) {
    if (to_row > from_row) {
      return 0;
    }
  }
  if (abs(to_row - from_row) != abs(to_col - from_col)) {
    return 0;
  }
  return 1;
}

void make_move(struct board *board, int from_row, int from_col, int to_row, int to_col) {
  board->pieces[to_row][to_col] = board->pieces[from_row][from_col];
  board->pieces[from_row][from_col].color = 0;
  if (to_row == 0 || to_row == BOARD_SIZE - 1) {
    board->pieces[to_row][to_col].king = 1;
  }
}

int is_winner(struct board *board) {
  int black_count = 0;
  int white_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->pieces[i][j].color == BLACK) {
        black_count++;
      } else if (board->pieces[i][j].color == WHITE) {
        white_count++;
      }
    }
  }
  if (black_count == 0) {
    return WHITE;
  } else if (white_count == 0) {
    return BLACK;
  } else {
    return 0;
  }
}

int main() {
  struct board board;
  memset(&board, 0, sizeof(struct board));
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i % 2 == j % 2) {
        if (i < 3) {
          board.pieces[i][j].color = BLACK;
        } else if (i > 4) {
          board.pieces[i][j].color = WHITE;
        }
      }
    }
  }
  print_board(&board);
  int turn = BLACK;
  while (1) {
    int from_row, from_col, to_row, to_col;
    printf("Player %d's turn:\n", turn);
    printf("Enter the coordinates of the piece you want to move (e.g. a1): ");
    char from[3];
    scanf("%s", from);
    from_row = from[1] - '1';
    from_col = from[0] - 'a';
    printf("Enter the coordinates of the square you want to move to (e.g. a1): ");
    char to[3];
    scanf("%s", to);
    to_row = to[1] - '1';
    to_col = to[0] - 'a';
    if (is_valid_move(&board, from_row, from_col, to_row, to_col)) {
      make_move(&board, from_row, from_col, to_row, to_col);
    } else {
      printf("Invalid move!\n");
      continue;
    }
    print_board(&board);
    int winner = is_winner(&board);
    if (winner == BLACK) {
      printf("Player 1 wins!\n");
      break;
    } else if (winner == WHITE) {
      printf("Player 2 wins!\n");
      break;
    }
    turn = turn == BLACK ? WHITE : BLACK;
  }
  return 0;
}