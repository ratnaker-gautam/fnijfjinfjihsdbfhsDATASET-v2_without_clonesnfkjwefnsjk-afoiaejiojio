//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21

// Directions
enum {
  DIR_NORTH = 0,
  DIR_EAST,
  DIR_SOUTH,
  DIR_WEST
};

// Cell states
enum {
  CELL_UNVISITED = 0,
  CELL_VISITED,
  CELL_WALL
};

// Maze data structure
struct maze {
  int width;
  int height;
  int cells[MAZE_WIDTH * MAZE_HEIGHT];
};

// Stack for DFS
struct stack {
  int top;
  int size;
  int *items;
};

// Initialize maze
void init_maze(struct maze *maze) {
  for (int i = 0; i < MAZE_WIDTH * MAZE_HEIGHT; i++) {
    maze->cells[i] = CELL_UNVISITED;
  }
}

// Print maze
void print_maze(struct maze *maze) {
  for (int i = 0; i < maze->height; i++) {
    for (int j = 0; j < maze->width; j++) {
      switch (maze->cells[i * maze->width + j]) {
        case CELL_UNVISITED:
          printf("?");
          break;
        case CELL_VISITED:
          printf(".");
          break;
        case CELL_WALL:
          printf("#");
          break;
      }
    }
    printf("\n");
  }
}

// Create stack
struct stack *create_stack(int size) {
  struct stack *stack = (struct stack *)malloc(sizeof(struct stack));
  stack->top = -1;
  stack->size = size;
  stack->items = (int *)malloc(sizeof(int) * size);
  return stack;
}

// Push to stack
void push(struct stack *stack, int item) {
  if (stack->top == stack->size - 1) {
    printf("Error: Stack overflow\n");
    return;
  }
  stack->items[++stack->top] = item;
}

// Pop from stack
int pop(struct stack *stack) {
  if (stack->top == -1) {
    printf("Error: Stack underflow\n");
    return -1;
  }
  return stack->items[stack->top--];
}

// Check if stack is empty
int is_empty(struct stack *stack) {
  return stack->top == -1;
}

// Get random direction
int get_random_direction() {
  return rand() % 4;
}

// Get opposite direction
int get_opposite_direction(int direction) {
  return (direction + 2) % 4;
}

// Get neighbor in given direction
int get_neighbor(struct maze *maze, int x, int y, int direction) {
  switch (direction) {
    case DIR_NORTH:
      return maze->cells[(y - 1) * maze->width + x];
    case DIR_EAST:
      return maze->cells[y * maze->width + (x + 1)];
    case DIR_SOUTH:
      return maze->cells[(y + 1) * maze->width + x];
    case DIR_WEST:
      return maze->cells[y * maze->width + (x - 1)];
  }
  return -1;
}

// Set neighbor in given direction
void set_neighbor(struct maze *maze, int x, int y, int direction, int value) {
  switch (direction) {
    case DIR_NORTH:
      maze->cells[(y - 1) * maze->width + x] = value;
      break;
    case DIR_EAST:
      maze->cells[y * maze->width + (x + 1)] = value;
      break;
    case DIR_SOUTH:
      maze->cells[(y + 1) * maze->width + x] = value;
      break;
    case DIR_WEST:
      maze->cells[y * maze->width + (x - 1)] = value;
      break;
  }
}

// Generate maze using DFS
void generate_maze(struct maze *maze) {
  // Initialize stack
  struct stack *stack = create_stack(MAZE_WIDTH * MAZE_HEIGHT);

  // Pick a random starting point
  int x = rand() % maze->width;
  int y = rand() % maze->height;

  // Mark starting point as visited
  maze->cells[y * maze->width + x] = CELL_VISITED;

  // Push starting point to stack
  push(stack, y * maze->width + x);

  while (!is_empty(stack)) {
    // Pop current cell from stack
    int cell = pop(stack);
    int x = cell % maze->width;
    int y = cell / maze->width;

    // Get list of unvisited neighbors
    int neighbors[4];
    int num_neighbors = 0;
    for (int i = 0; i < 4; i++) {
      int neighbor = get_neighbor(maze, x, y, i);
      if (neighbor == CELL_UNVISITED) {
        neighbors[num_neighbors++] = i;
      }
    }

    // If there are unvisited neighbors, pick one randomly
    if (num_neighbors > 0) {
      int direction = neighbors[rand() % num_neighbors];

      // Mark neighbor as visited and push to stack
      int neighbor_x = x + (direction == DIR_EAST) - (direction == DIR_WEST);
      int neighbor_y = y + (direction == DIR_SOUTH) - (direction == DIR_NORTH);
      maze->cells[neighbor_y * maze->width + neighbor_x] = CELL_VISITED;
      push(stack, neighbor_y * maze->width + neighbor_x);

      // Knock down wall between current cell and neighbor
      set_neighbor(maze, x, y, direction, CELL_VISITED);
      set_neighbor(maze, neighbor_x, neighbor_y, get_opposite_direction(direction), CELL_VISITED);
    }
  }
}

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create maze
  struct maze maze;
  maze.width = MAZE_WIDTH;
  maze.height = MAZE_HEIGHT;
  init_maze(&maze);

  // Generate maze
  generate_maze(&maze);

  // Print maze
  print_maze(&maze);

  return 0;
}