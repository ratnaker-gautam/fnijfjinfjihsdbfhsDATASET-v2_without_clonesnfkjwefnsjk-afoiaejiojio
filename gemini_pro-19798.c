//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// board representation
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// player representation
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

// move representation
typedef struct {
  int from_row;
  int from_col;
  int to_row;
  int to_col;
} Move;

// function prototypes
void init_board();
void print_board();
Move get_move(char player);
int is_valid_move(Move move, char player);
void make_move(Move move, char player);
int check_winner();

int main() {
  // initialize the board
  init_board();

  // print the initial board
  print_board();

  // main game loop
  while (1) {
    // get white's move
    Move white_move = get_move(WHITE);

    // check if white's move is valid
    if (!is_valid_move(white_move, WHITE)) {
      printf("Invalid move for white!\n");
      continue;
    }

    // make white's move
    make_move(white_move, WHITE);

    // print the updated board
    print_board();

    // check if white has won
    int winner = check_winner();
    if (winner == WHITE) {
      printf("White wins!\n");
      break;
    } else if (winner == BLACK) {
      printf("Black wins!\n");
      break;
    }

    // get black's move
    Move black_move = get_move(BLACK);

    // check if black's move is valid
    if (!is_valid_move(black_move, BLACK)) {
      printf("Invalid move for black!\n");
      continue;
    }

    // make black's move
    make_move(black_move, BLACK);

    // print the updated board
    print_board();

    // check if black has won
    winner = check_winner();
    if (winner == WHITE) {
      printf("White wins!\n");
      break;
    } else if (winner == BLACK) {
      printf("Black wins!\n");
      break;
    }
  }

  return 0;
}

void init_board() {
  // initialize the board with starting pieces
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i == 1 || i == 6) {
        board[i][j] = (i == 1) ? BLACK : WHITE;
      } else {
        board[i][j] = EMPTY;
      }
    }
  }
}

void print_board() {
  // print the board to the console
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }

  printf("\n");
}

Move get_move(char player) {
  // get the move from the player
  Move move;
  printf("Enter your move (%s): ", (player == WHITE) ? "white" : "black");
  scanf("%d %d %d %d", &move.from_row, &move.from_col, &move.to_row, &move.to_col);

  // adjust the row and column indices to be 0-based
  move.from_row--;
  move.from_col--;
  move.to_row--;
  move.to_col--;

  return move;
}

int is_valid_move(Move move, char player) {
  // check if the move is within the bounds of the board
  if (move.from_row < 0 || move.from_row >= BOARD_SIZE || move.from_col < 0 || move.from_col >= BOARD_SIZE) {
    return 0;
  }

  if (move.to_row < 0 || move.to_row >= BOARD_SIZE || move.to_col < 0 || move.to_col >= BOARD_SIZE) {
    return 0;
  }

  // check if the move is from an empty square
  if (board[move.from_row][move.from_col] != player) {
    return 0;
  }

  // check if the move is to an empty square
  if (board[move.to_row][move.to_col] != EMPTY) {
    return 0;
  }

  // check if the move is a valid move for the player
  // (e.g. pawns can only move forward, knights can only move in an L-shape, etc.)
  switch (player) {
    case WHITE:
      // pawns can only move forward
      if (move.to_row - move.from_row != 1) {
        return 0;
      }

      // pawns can only move one column to the left or right if capturing
      if (move.to_col - move.from_col != 0 && move.to_col - move.from_col != 1) {
        return 0;
      }
      break;

    case BLACK:
      // pawns can only move forward
      if (move.from_row - move.to_row != 1) {
        return 0;
      }

      // pawns can only move one column to the left or right if capturing
      if (move.to_col - move.from_col != 0 && move.to_col - move.from_col != -1) {
        return 0;
      }
      break;
  }

  return 1;
}

void make_move(Move move, char player) {
  // make the move on the board
  board[move.from_row][move.from_col] = EMPTY;
  board[move.to_row][move.to_col] = player;
}

int check_winner() {
  // check if there are any remaining pieces for either player
  int white_count = 0;
  int black_count = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == WHITE) {
        white_count++;
      } else if (board[i][j] == BLACK) {
        black_count++;
      }
    }
  }

  if (white_count == 0) {
    return BLACK;
  } else if (black_count == 0) {
    return WHITE;
  } else {
    return 0;
  }
}