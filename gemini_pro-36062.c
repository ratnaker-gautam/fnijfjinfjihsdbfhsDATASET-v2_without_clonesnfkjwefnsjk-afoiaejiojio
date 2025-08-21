//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10

char maze[MAX_ROWS][MAX_COLS];
int start_row, start_col;
int end_row, end_col;

int visited[MAX_ROWS][MAX_COLS];
int path[MAX_ROWS][MAX_COLS];

void print_maze() {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(int row, int col) {
  return row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS && maze[row][col] != '#' && !visited[row][col];
}

int find_path() {
  if (start_row == end_row && start_col == end_col) {
    return 1;
  }

  visited[start_row][start_col] = 1;

  if (is_valid_move(start_row - 1, start_col)) {
    start_row--;
    if (find_path()) {
      return 1;
    }
    start_row++;
  }

  if (is_valid_move(start_row + 1, start_col)) {
    start_row++;
    if (find_path()) {
      return 1;
    }
    start_row--;
  }

  if (is_valid_move(start_row, start_col - 1)) {
    start_col--;
    if (find_path()) {
      return 1;
    }
    start_col++;
  }

  if (is_valid_move(start_row, start_col + 1)) {
    start_col++;
    if (find_path()) {
      return 1;
    }
    start_col--;
  }

  visited[start_row][start_col] = 0;
  return 0;
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      maze[i][j] = (rand() % 100 < 25) ? '#' : ' ';
    }
  }

  maze[0][0] = 'S';
  maze[MAX_ROWS - 1][MAX_COLS - 1] = 'E';

  start_row = 0;
  start_col = 0;
  end_row = MAX_ROWS - 1;
  end_col = MAX_COLS - 1;

  print_maze();

  if (find_path()) {
    printf("Path found!\n");

    int row = start_row;
    int col = start_col;

    while (row != end_row || col != end_col) {
      path[row][col] = 1;

      if (row - 1 >= 0 && path[row - 1][col]) {
        row--;
      } else if (row + 1 < MAX_ROWS && path[row + 1][col]) {
        row++;
      } else if (col - 1 >= 0 && path[row][col - 1]) {
        col--;
      } else if (col + 1 < MAX_COLS && path[row][col + 1]) {
        col++;
      }
    }

    print_maze();
  } else {
    printf("No path found.\n");
  }

  return 0;
}