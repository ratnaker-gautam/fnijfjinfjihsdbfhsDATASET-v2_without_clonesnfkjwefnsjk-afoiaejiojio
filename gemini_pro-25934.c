//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maze dimensions
#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

// Define the possible directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the maze data structure
typedef struct {
  int x;
  int y;
  int visited;
  int walls[4]; // 0 = north, 1 = east, 2 = south, 3 = west
} cell_t;

// Define the stack data structure
typedef struct {
  int size;
  cell_t *cells[MAZE_WIDTH * MAZE_HEIGHT];
} stack_t;

// Initialize the maze
void init_maze(cell_t maze[MAZE_WIDTH][MAZE_HEIGHT]) {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j].x = i;
      maze[i][j].y = j;
      maze[i][j].visited = 0;
      for (int k = 0; k < 4; k++) {
        maze[i][j].walls[k] = 1;
      }
    }
  }
}

// Push a cell onto the stack
void push(stack_t *stack, cell_t *cell) {
  stack->cells[stack->size++] = cell;
}

// Pop a cell from the stack
cell_t *pop(stack_t *stack) {
  return stack->cells[--stack->size];
}

// Get a random neighbor of a cell
cell_t *get_random_neighbor(cell_t maze[MAZE_WIDTH][MAZE_HEIGHT], cell_t *cell) {
  int directions[4] = {NORTH, EAST, SOUTH, WEST};
  int num_neighbors = 0;
  for (int i = 0; i < 4; i++) {
    int x = cell->x + (directions[i] == EAST ? 1 : (directions[i] == WEST ? -1 : 0));
    int y = cell->y + (directions[i] == SOUTH ? 1 : (directions[i] == NORTH ? -1 : 0));
    if (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && !maze[x][y].visited) {
      num_neighbors++;
    }
  }
  if (num_neighbors == 0) {
    return NULL;
  }
  int random_index = rand() % num_neighbors;
  for (int i = 0; i < 4; i++) {
    int x = cell->x + (directions[i] == EAST ? 1 : (directions[i] == WEST ? -1 : 0));
    int y = cell->y + (directions[i] == SOUTH ? 1 : (directions[i] == NORTH ? -1 : 0));
    if (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && !maze[x][y].visited) {
      if (random_index == 0) {
        return &maze[x][y];
      }
      random_index--;
    }
  }
  return NULL;
}

// Generate the maze
void generate_maze(cell_t maze[MAZE_WIDTH][MAZE_HEIGHT]) {
  // Initialize the stack
  stack_t stack;
  stack.size = 0;

  // Push the starting cell onto the stack
  push(&stack, &maze[0][0]);

  // While the stack is not empty
  while (stack.size > 0) {
    // Pop the top cell from the stack
    cell_t *cell = pop(&stack);

    // Mark the cell as visited
    cell->visited = 1;

    // Get a random neighbor of the cell
    cell_t *neighbor = get_random_neighbor(maze, cell);

    // If there is a neighbor, push it onto the stack
    if (neighbor != NULL) {
      // Remove the wall between the cell and the neighbor
      int direction = 0;
      if (cell->x == neighbor->x) {
        direction = (cell->y > neighbor->y ? NORTH : SOUTH);
      } else {
        direction = (cell->x > neighbor->x ? WEST : EAST);
      }
      cell->walls[direction] = 0;
      neighbor->walls[(direction + 2) % 4] = 0;

      // Push the neighbor onto the stack
      push(&stack, neighbor);
    }
  }
}

// Print the maze
void print_maze(cell_t maze[MAZE_WIDTH][MAZE_HEIGHT]) {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("+");
      if (maze[i][j].walls[WEST] == 0) {
        printf(" ");
      } else {
        printf("|");
      }
    }
    printf("+\n");
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j].walls[NORTH] == 0) {
        printf(" ");
      } else {
        printf("-");
      }
      printf(" ");
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the maze
  cell_t maze[MAZE_WIDTH][MAZE_HEIGHT];
  init_maze(maze);

  // Generate the maze
  generate_maze(maze);

  // Print the maze
  print_maze(maze);

  return 0;
}