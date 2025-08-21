//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define ROWS 10
#define COLS 10

// Initialize the game board
char board[ROWS][COLS];
bool visited[ROWS][COLS];
int steps = 0;

// Function to print the game board
void print_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is valid
bool is_valid(int row, int col) {
  return row >= 0 && row < ROWS && col >= 0 && col < COLS && !visited[row][col];
}

// Function to perform a depth-first search
bool dfs(int row, int col) {
  if (row == ROWS - 1 && col == COLS - 1) {
    return true;
  }

  visited[row][col] = true;
  steps++;

  // Check all adjacent cells
  if (is_valid(row - 1, col)) {
    if (dfs(row - 1, col)) {
      return true;
    }
  }
  if (is_valid(row + 1, col)) {
    if (dfs(row + 1, col)) {
      return true;
    }
  }
  if (is_valid(row, col - 1)) {
    if (dfs(row, col - 1)) {
      return true;
    }
  }
  if (is_valid(row, col + 1)) {
    if (dfs(row, col + 1)) {
      return true;
    }
  }

  visited[row][col] = false;
  steps--;
  return false;
}

// Main function
int main() {
  // Initialize the game board with obstacles
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = (i + j) % 3 == 0 ? '#' : '.';
    }
  }

  // Print the game board
  print_board();

  // Start the depth-first search
  if (dfs(0, 0)) {
    printf("You escaped the maze in %d steps!\n", steps);
  } else {
    printf("No way out!\n");
  }

  return 0;
}