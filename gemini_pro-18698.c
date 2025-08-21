//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define START_ROW 0
#define START_COL 0
#define END_ROW 4
#define END_COL 4

// Grid of cells
char grid[NUM_ROWS][NUM_COLS] = {
  {'#', '#', '#', '#', '#'},
  {'#', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', ' ', '#'},
  {'#', ' ', ' ', ' ', '#'},
  {'#', '#', '#', '#', '#'}
};

// Queue of cells to visit
typedef struct {
  int row;
  int col;
} QueueItem;

QueueItem queue[NUM_ROWS * NUM_COLS];
int queueFront = 0;
int queueRear = 0;

// Enqueue a cell
void enqueue(int row, int col) {
  queue[queueRear].row = row;
  queue[queueRear].col = col;
  queueRear++;
}

// Dequeue a cell
QueueItem dequeue() {
  QueueItem item = queue[queueFront];
  queueFront++;
  return item;
}

// Is the queue empty?
bool isQueueEmpty() {
  return queueFront == queueRear;
}

// Find the path from the start to the end
void findPath() {
  // Initialize the grid
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      grid[i][j] = '#';
    }
  }

  // Mark the start and end cells
  grid[START_ROW][START_COL] = 'S';
  grid[END_ROW][END_COL] = 'E';

  // Enqueue the start cell
  enqueue(START_ROW, START_COL);

  // While the queue is not empty
  while (!isQueueEmpty()) {
    // Dequeue the next cell
    QueueItem item = dequeue();

    // If the cell is the end cell, we have found a path
    if (item.row == END_ROW && item.col == END_COL) {
      break;
    }

    // Mark the cell as visited
    grid[item.row][item.col] = '.';

    // Enqueue the adjacent cells
    if (item.row > 0 && grid[item.row - 1][item.col] != '#') {
      enqueue(item.row - 1, item.col);
    }
    if (item.col > 0 && grid[item.row][item.col - 1] != '#') {
      enqueue(item.row, item.col - 1);
    }
    if (item.row < NUM_ROWS - 1 && grid[item.row + 1][item.col] != '#') {
      enqueue(item.row + 1, item.col);
    }
    if (item.col < NUM_COLS - 1 && grid[item.row][item.col + 1] != '#') {
      enqueue(item.row, item.col + 1);
    }
  }

  // Print the grid
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  findPath();
  return 0;
}