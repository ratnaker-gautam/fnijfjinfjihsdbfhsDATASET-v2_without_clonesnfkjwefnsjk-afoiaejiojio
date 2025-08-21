//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

// Define the maze
int maze[MAZE_SIZE][MAZE_SIZE] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the directions
int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

// Define the queue
struct queue {
  int x;
  int y;
  struct queue *next;
};

// Initialize the queue
struct queue *head = NULL;
struct queue *tail = NULL;

// Add an element to the queue
void enqueue(int x, int y) {
  struct queue *new_element = malloc(sizeof(struct queue));
  new_element->x = x;
  new_element->y = y;
  new_element->next = NULL;
  if (head == NULL) {
    head = new_element;
  } else {
    tail->next = new_element;
  }
  tail = new_element;
}

// Remove an element from the queue
void dequeue() {
  if (head != NULL) {
    struct queue *temp = head;
    head = head->next;
    free(temp);
  }
}

// Check if the queue is empty
int is_empty() {
  return head == NULL;
}

// Find the path from the start to the end of the maze using breadth-first search
int find_path() {
  // Initialize the visited array
  int visited[MAZE_SIZE][MAZE_SIZE] = {0};

  // Add the starting point to the queue
  enqueue(START_X, START_Y);

  // While the queue is not empty
  while (!is_empty()) {
    // Get the next element from the queue
    int x = head->x;
    int y = head->y;
    dequeue();

    // Check if the current element is the end of the maze
    if (x == END_X && y == END_Y) {
      return 1;
    }

    // Mark the current element as visited
    visited[x][y] = 1;

    // Check each of the four directions
    for (int i = 0; i < 4; i++) {
      int new_x = x + dx[i];
      int new_y = y + dy[i];

      // Check if the new element is valid and not visited
      if (new_x >= 0 && new_x < MAZE_SIZE && new_y >= 0 && new_y < MAZE_SIZE && !visited[new_x][new_y] && maze[new_x][new_y] == 0) {
        // Add the new element to the queue
        enqueue(new_x, new_y);
      }
    }
  }

  // No path found
  return 0;
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Print the maze
  print_maze();

  // Find the path from the start to the end of the maze
  int found = find_path();

  // Print the result
  if (found) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}