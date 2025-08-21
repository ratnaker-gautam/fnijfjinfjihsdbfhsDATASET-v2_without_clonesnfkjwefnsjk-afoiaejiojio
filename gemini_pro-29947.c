//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Defining a 2D array to represent the grid
char grid[10][10] = {
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#'},
  {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
  {'#', ' ', '#', ' ', '#', ' ', '#', '#', ' ', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#'},
  {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
  {'#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#'},
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

// Defining the dimensions of the grid
#define ROWS 10
#define COLS 10

// Defining the starting and ending points of the path
int start_row = 1;
int start_col = 1;
int end_row = 8;
int end_col = 8;

// Defining the queue for breadth-first search
typedef struct queue_node {
  int row;
  int col;
} queue_node;

queue_node queue[ROWS * COLS];
int front = 0;
int rear = 0;

// Function to add a node to the queue
void enqueue(int row, int col) {
  queue[rear].row = row;
  queue[rear].col = col;
  rear++;
}

// Function to remove a node from the queue
queue_node dequeue() {
  queue_node node = queue[front];
  front++;
  return node;
}

// Function to check if the queue is empty
bool is_queue_empty() {
  return front == rear;
}

// Function to check if a given cell is valid
bool is_valid_cell(int row, int col) {
  return row >= 0 && row < ROWS && col >= 0 && col < COLS && grid[row][col] != '#';
}

// Function to find the path using breadth-first search
void find_path() {
  // Creating a 2D array to store the distances from the starting point
  int distances[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      distances[i][j] = -1;
    }
  }

  // Setting the distance of the starting point to 0
  distances[start_row][start_col] = 0;

  // Enqueueing the starting point
  enqueue(start_row, start_col);

  // While the queue is not empty, continue searching for the path
  while (!is_queue_empty()) {
    // Dequeue the current node
    queue_node current_node = dequeue();

    // Check if the current node is the ending point
    if (current_node.row == end_row && current_node.col == end_col) {
      // Path found!
      break;
    }

    // Check the four adjacent cells of the current node
    int adjacent_rows[] = {current_node.row - 1, current_node.row + 1, current_node.row, current_node.row};
    int adjacent_cols[] = {current_node.col, current_node.col, current_node.col - 1, current_node.col + 1};

    for (int i = 0; i < 4; i++) {
      int adjacent_row = adjacent_rows[i];
      int adjacent_col = adjacent_cols[i];

      // Check if the adjacent cell is valid
      if (is_valid_cell(adjacent_row, adjacent_col)) {
        // Calculate the distance to the adjacent cell
        int distance = distances[current_node.row][current_node.col] + 1;

        // If the distance to the adjacent cell is less than the current distance, update the distance and enqueue the adjacent cell
        if (distances[adjacent_row][adjacent_col] == -1 || distance < distances[adjacent_row][adjacent_col]) {
          distances[adjacent_row][adjacent_col] = distance;
          enqueue(adjacent_row, adjacent_col);
        }
      }
    }
  }

  // If the path was found, print it
  if (distances[end_row][end_col] != -1) {
    printf("Path found!\n");

    // Backtrack from the ending point to the starting point
    int row = end_row;
    int col = end_col;
    while (row != start_row || col != start_col) {
      // Print the current cell
      printf("(%d, %d)\n", row, col);

      // Check the four adjacent cells of the current cell
      int adjacent_rows[] = {row - 1, row + 1, row, row};
      int adjacent_cols[] = {col, col, col - 1, col + 1};

      for (int i = 0; i < 4; i++) {
        int adjacent_row = adjacent_rows[i];
        int adjacent_col = adjacent_cols[i];

        // Check if the adjacent cell is valid and has a distance one less than the current cell
        if (is_valid_cell(adjacent_row, adjacent_col) && distances[adjacent_row][adjacent_col] == distances[row][col] - 1) {
          // Move to the adjacent cell
          row = adjacent_row;
          col = adjacent_col;
          break;
        }
      }
    }
  } else {
    printf("No path found.\n");
  }
}

// Main function
int main() {
  // Find the path using breadth-first search
  find_path();

  return 0;
}