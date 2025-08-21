//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>

// Function to draw the game board
void draw_board(int board[][50], int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < 50; j++) {
      if (board[i][j] == 1) {
        printf("O");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Function to update the game board
void update_board(int board[][50], int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < 50; j++) {
      int alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 || l == 0) {
            continue;
          }
          if (board[i + k][j + l] == 1) {
            alive_neighbors++;
          }
        }
      }
      if (alive_neighbors < 2 || alive_neighbors > 3) {
        board[i][j] = 0;
      } else {
        board[i][j] = 1;
      }
    }
  }
}

int main() {
  int board[][50] = {{1, 1, 1, 1, 1},
                     {1, 1, 1, 1, 1},
                     {1, 1, 1, 1, 1},
                     {1, 1, 1, 1, 1},
                     {1, 1, 1, 1, 1}};
  int size = sizeof(board) / sizeof(board[0]);

  draw_board(board, size);

  for (int i = 0; i < 100; i++) {
    update_board(board, size);
    draw_board(board, size);
    printf("Generation %d\n", i);
  }

  return 0;
}