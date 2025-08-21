//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21

int maze[MAZE_WIDTH][MAZE_HEIGHT];

void generate_maze();
void print_maze();
void solve_maze();

int main() {
  srand(time(NULL));
  generate_maze();
  print_maze();
  solve_maze();
  return 0;
}

void generate_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = 1;
    }
  }

  int current_cell_x = 1;
  int current_cell_y = 1;

  while (1) {
    int possible_moves[4];
    int num_possible_moves = 0;

    if (current_cell_x - 2 >= 0 && maze[current_cell_x - 2][current_cell_y] == 1) {
      possible_moves[num_possible_moves++] = 0;
    }
    if (current_cell_y - 2 >= 0 && maze[current_cell_x][current_cell_y - 2] == 1) {
      possible_moves[num_possible_moves++] = 1;
    }
    if (current_cell_x + 2 < MAZE_WIDTH && maze[current_cell_x + 2][current_cell_y] == 1) {
      possible_moves[num_possible_moves++] = 2;
    }
    if (current_cell_y + 2 < MAZE_HEIGHT && maze[current_cell_x][current_cell_y + 2] == 1) {
      possible_moves[num_possible_moves++] = 3;
    }

    if (num_possible_moves == 0) {
      break;
    }

    int move = possible_moves[rand() % num_possible_moves];

    switch (move) {
      case 0:
        maze[current_cell_x - 1][current_cell_y] = 0;
        maze[current_cell_x - 2][current_cell_y] = 0;
        current_cell_x -= 2;
        break;
      case 1:
        maze[current_cell_x][current_cell_y - 1] = 0;
        maze[current_cell_x][current_cell_y - 2] = 0;
        current_cell_y -= 2;
        break;
      case 2:
        maze[current_cell_x + 1][current_cell_y] = 0;
        maze[current_cell_x + 2][current_cell_y] = 0;
        current_cell_x += 2;
        break;
      case 3:
        maze[current_cell_x][current_cell_y + 1] = 0;
        maze[current_cell_x][current_cell_y + 2] = 0;
        current_cell_y += 2;
        break;
    }
  }
}

void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void solve_maze() {
  int current_cell_x = 1;
  int current_cell_y = 1;
  int steps = 0;

  while (current_cell_x != MAZE_WIDTH - 2 || current_cell_y != MAZE_HEIGHT - 2) {
    int possible_moves[4];
    int num_possible_moves = 0;

    if (current_cell_x - 1 >= 0 && maze[current_cell_x - 1][current_cell_y] == 0) {
      possible_moves[num_possible_moves++] = 0;
    }
    if (current_cell_y - 1 >= 0 && maze[current_cell_x][current_cell_y - 1] == 0) {
      possible_moves[num_possible_moves++] = 1;
    }
    if (current_cell_x + 1 < MAZE_WIDTH && maze[current_cell_x + 1][current_cell_y] == 0) {
      possible_moves[num_possible_moves++] = 2;
    }
    if (current_cell_y + 1 < MAZE_HEIGHT && maze[current_cell_x][current_cell_y + 1] == 0) {
      possible_moves[num_possible_moves++] = 3;
    }

    if (num_possible_moves == 0) {
      break;
    }

    int move = possible_moves[rand() % num_possible_moves];

    switch (move) {
      case 0:
        current_cell_x--;
        break;
      case 1:
        current_cell_y--;
        break;
      case 2:
        current_cell_x++;
        break;
      case 3:
        current_cell_y++;
        break;
    }

    steps++;
  }

  printf("Steps: %d\n", steps);
}