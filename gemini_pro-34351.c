//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: brave
#include <assert.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BOARD_SIZE 100
#define MAX_NEIGHBORS 8

typedef struct {
  bool cells[BOARD_SIZE][BOARD_SIZE];
  bool next[BOARD_SIZE][BOARD_SIZE];
} board;

typedef struct {
  int rows;
  int cols;
  int count;
} neighbor_info;

void init_board(board *b) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      b->cells[i][j] = rand() % 2;
    }
  }
}

void print_board(const board *b) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      putchar(b->cells[i][j] ? '#' : '.');
    }
    putchar('\n');
  }
}

void copy_board(const board *src, board *dst) {
  memcpy(dst, src, sizeof(*dst));
}

int count_neighbors(const board *b, int row, int col) {
  neighbor_info n = {
    .rows = BOARD_SIZE,
    .cols = BOARD_SIZE,
    .count = 0,
  };

  if (row > 0) {
    if (col > 0) {
      n.count += b->cells[row - 1][col - 1];
    }
    n.count += b->cells[row - 1][col];
    if (col < BOARD_SIZE - 1) {
      n.count += b->cells[row - 1][col + 1];
    }
  }
  if (col > 0) {
    n.count += b->cells[row][col - 1];
  }
  if (col < BOARD_SIZE - 1) {
    n.count += b->cells[row][col + 1];
  }
  if (row < BOARD_SIZE - 1) {
    if (col > 0) {
      n.count += b->cells[row + 1][col - 1];
    }
    n.count += b->cells[row + 1][col];
    if (col < BOARD_SIZE - 1) {
      n.count += b->cells[row + 1][col + 1];
    }
  }

  return n.count;
}

void update_board(const board *src, board *dst) {
  copy_board(src, dst);

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      int neighbors = count_neighbors(src, i, j);
      if (src->cells[i][j]) {
        if (neighbors < 2 || neighbors > 3) {
          dst->cells[i][j] = false;
        }
      } else {
        if (neighbors == 3) {
          dst->cells[i][j] = true;
        }
      }
    }
  }
}

void run_game_of_life(board *b) {
  struct timespec start;
  clock_gettime(CLOCK_MONOTONIC, &start);

  while (1) {
    update_board(b, b);

    struct timespec end;
    clock_gettime(CLOCK_MONOTONIC, &end);
    if (end.tv_sec - start.tv_sec >= 1) {
      system("clear");
      print_board(b);
      start = end;
    }

    usleep(100000);
  }
}

int main(int argc, char **argv) {
  board b;

  signal(SIGINT, SIG_IGN);
  init_board(&b);
  run_game_of_life(&b);

  return EXIT_SUCCESS;
}