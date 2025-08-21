//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 8  // board size
#define M 64 // max moves
#define W 32 // white player color
#define B 33 // black player color

// struct to represent the board
struct board {
  char board[N][N];
  int move_count;
};

// function to generate the initial board
void init_board(struct board *b) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      b->board[i][j] = (i + j) % 2 == 0 ? W : B;
    }
  }
  b->move_count = 0;
}

// function to make a move
void make_move(struct board *b, int i, int j) {
  if (b->board[i][j] == W) {
    b->board[i][j] = B;
  } else {
    b->board[i][j] = W;
  }
  b->move_count++;
}

// function to check if the game is over
int game_over(struct board *b) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (b->board[i][j] == 0) {
        return 0;
      }
    }
  }
  return 1;
}

// function to print the board
void print_board(struct board *b) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%c", b->board[i][j]);
    }
    printf("\n");
  }
}

// function to make random moves until the game is over
void play_game(struct board *b) {
  int i, j;
  int move_count = 0;

  while (move_count < M && !game_over(b)) {
    // generate a random move
    i = (int) (N * (rand() / (RAND_MAX + 1.0)));
    j = (int) (N * (rand() / (RAND_MAX + 1.0)));

    make_move(b, i, j);

    move_count++;
  }
}

int main() {
  struct board b;

  init_board(&b);
  play_game(&b);

  print_board(&b);

  return 0;
}