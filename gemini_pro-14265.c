//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to simulate
#define GENERATIONS 100

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Create the game board
int board[HEIGHT][WIDTH];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] == DEAD ? ' ' : '*');
    }
    printf("\n");
  }
}

// Count the number of living neighbors for a given cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int nx = x + i;
      int ny = y + j;
      if (nx < 0 || nx >= HEIGHT || ny < 0 || ny >= WIDTH) {
        continue;
      }
      count += board[nx][ny];
    }
  }
  return count;
}

// Update the game board for the next generation
void update_board() {
  int new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j] == ALIVE) {
        new_board[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
      } else {
        new_board[i][j] = neighbors == 3 ? ALIVE : DEAD;
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Simulate the game of life
void simulate() {
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
    print_board();
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  init_board();
  simulate();
  return 0;
}