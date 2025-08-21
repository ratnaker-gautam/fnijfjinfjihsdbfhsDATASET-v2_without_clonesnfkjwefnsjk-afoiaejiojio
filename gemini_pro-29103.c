//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: random
#include <stdio.h>
#include <stdlib.h>

// Piece types
#define P 1
#define N 2
#define B 3
#define R 4
#define Q 5
#define K 6

// Piece colors
#define W 1
#define B 2

// Board size
#define SIZE 8

// Board representation
char board[SIZE][SIZE];

// Piece movements
int piece_moves[6][8] = {
  {0,  0,  0,  0,  0,  0,  0,  0}, // P
  {1,  1, -1, -1, 2,  2, -2, -2}, // N
  {1, -1, 1, -1, 0,  0,  0,  0}, // B
  {1,  0, 0, -1, 0,  0,  0,  0}, // R
  {1,  1, 1,  1, 0,  0, -1, -1}, // Q
  {1, -1, 1, -1, 0,  0,  0,  0}  // K
};

// Piece values
int piece_values[6] = {1, 3, 3, 5, 9, 100};

// Initialize the board
void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (i == 1) {
        board[i][j] = P | B;
      } else if (i == 6) {
        board[i][j] = P | W;
      } else if (i == 0 || i == 7) {
        switch (j) {
          case 0:
          case 7:
            board[i][j] = R | (i == 0 ? B : W);
            break;
          case 1:
          case 6:
            board[i][j] = N | (i == 0 ? B : W);
            break;
          case 2:
          case 5:
            board[i][j] = B | (i == 0 ? B : W);
            break;
          case 3:
            board[i][j] = Q | (i == 0 ? B : W);
            break;
          case 4:
            board[i][j] = K | (i == 0 ? B : W);
            break;
        }
      } else {
        board[i][j] = 0;
      }
    }
  }
}

// Print the board
void print_board() {
  printf("   a b c d e f g h\n");
  for (int i = 0; i < SIZE; i++) {
    printf("%d ", SIZE - i);
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        printf(" .");
      } else {
        char piece = (board[i][j] & P) ? 'P' :
                      (board[i][j] & N) ? 'N' :
                      (board[i][j] & B) ? 'B' :
                      (board[i][j] & R) ? 'R' :
                      (board[i][j] & Q) ? 'Q' :
                      (board[i][j] & K) ? 'K' : ' ';
        printf(" %c", (board[i][j] & B) ? piece + 32 : piece);
      }
    }
    printf("\n");
  }
}

// Get all possible moves for a piece
int get_moves(int x, int y, int piece, int moves[8]) {
  int move_count = 0;
  int color = board[x][y] & B;
  for (int i = 0; i < 8; i++) {
    int dx = piece_moves[piece][i * 2];
    int dy = piece_moves[piece][i * 2 + 1];
    int nx = x + dx;
    int ny = y + dy;
    while (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
      if (board[nx][ny] == 0) {
        moves[move_count++] = nx * SIZE + ny;
      } else if ((board[nx][ny] & B) != color) {
        moves[move_count++] = nx * SIZE + ny;
        break;
      } else {
        break;
      }
      nx += dx;
      ny += dy;
    }
  }
  return move_count;
}

// Evaluate a board position
int evaluate() {
  int score = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] != 0) {
        score += piece_values[board[i][j] & P] * ((board[i][j] & B) == W ? 1 : -1);
      }
    }
  }
  return score;
}

// Make a move
void make_move(int move) {
  int x = move / SIZE;
  int y = move % SIZE;
  int piece = board[x][y];
  board[x][y] = 0;
  int dx, dy;
  do {
    dx = rand() % 3 - 1;
    dy = rand() % 3 - 1;
  } while (dx == 0 && dy == 0);
  int nx = x + dx;
  int ny = y + dy;
  while (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
    if (board[nx][ny] == 0) {
      board[nx][ny] = piece;
      break;
    } else {
      nx += dx;
      ny += dy;
    }
  }
}

// Play a game
void play_game() {
  init_board();
  print_board();
  while (1) {
    // Get all possible moves for white pieces
    int moves[100];
    int move_count = 0;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if ((board[i][j] & B) == W) {
          move_count += get_moves(i, j, board[i][j] & P, moves + move_count);
        }
      }
    }
    // Make a random move for white
    if (move_count > 0) {
      int move = moves[rand() % move_count];
      make_move(move);
      print_board();
    } else {
      printf("White has no moves. Black wins.\n");
      break;
    }
    // Get all possible moves for black pieces
    move_count = 0;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if ((board[i][j] & B) == B) {
          move_count += get_moves(i, j, board[i][j] & P, moves + move_count);
        }
      }
    }
    // Make a random move for black
    if (move_count > 0) {
      int move = moves[rand() % move_count];
      make_move(move);
      print_board();
    } else {
      printf("Black has no moves. White wins.\n");
      break;
    }
  }
}

// Main function
int main() {
  play_game();
  return 0;
}