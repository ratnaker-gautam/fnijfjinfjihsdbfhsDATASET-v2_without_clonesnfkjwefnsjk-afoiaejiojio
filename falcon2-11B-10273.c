//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int x;
  int y;
} Point;

void print_game_board(int* board, int width, int height) {
  int i, j;

  for (i = 0; i < height; i++) {
    for (j = 0; j < width; j++) {
      if (board[i * width + j] == 1) {
        printf("* ");
      } else {
        printf("   ");
      }
    }
    printf("\n");
  }
}

int main(void) {
  int board[5][5] = {
    {1, 0, 0, 0, 0},
    {0, 1, 1, 0, 0},
    {0, 0, 1, 1, 0},
    {0, 0, 0, 1, 1},
    {0, 0, 0, 0, 1}
  };
  int width = 5;
  int height = 5;

  printf("Game of Life:\n");
  print_game_board(board, width, height);

  for (int i = 0; i < 10; i++) {
    int new_board[width][height];
    int alive_neighbours[width * height];

    for (int i = 0; i < width * height; i++) {
      alive_neighbours[i] = 0;
    }

    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        int x = i - 1;
        int y = j - 1;

        if (x >= 0 && y >= 0 && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i - 1;
        y = j + 1;

        if (x >= 0 && y < height && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i + 1;
        y = j - 1;

        if (x < height && y >= 0 && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i + 1;
        y = j + 1;

        if (x < height && y < width && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i - 1;
        y = j + 1;

        if (x >= 0 && y < height && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i + 1;
        y = j;

        if (x < height && y < width && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i - 1;
        y = j + 1;

        if (x >= 0 && y < height && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i;
        y = j - 1;

        if (x < height && y >= 0 && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }

        x = i;
        y = j + 1;

        if (x < height && y < width && x < height && y < width) {
          alive_neighbours[i * width + j] += board[x][y];
        }
      }
    }

    for (int i = 0; i < width * height; i++) {
      if (alive_neighbours[i] < 2 || alive_neighbours[i] > 3) {
        new_board[i / width][i % width] = 0;
      } else {
        new_board[i / width][i % width] = 1;
      }
    }

    for (int i = 0; i < width; i++) {
      for (int j = 0; j < height; j++) {
        board[i][j] = new_board[i][j];
      }
    }

    printf("Generation %d:\n", i + 1);
    print_game_board(board, width, height);
  }

  return 0;
}