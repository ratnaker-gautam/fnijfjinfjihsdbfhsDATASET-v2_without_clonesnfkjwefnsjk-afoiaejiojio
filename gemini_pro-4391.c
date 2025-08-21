//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAZE_WIDTH  50
#define MAZE_HEIGHT 20
#define WALL        '#'
#define SPACE       ' '
#define START       'S'
#define END         'E'

// Global variables
char maze[MAZE_HEIGHT][MAZE_WIDTH + 1]; // +1 for null terminator
int start_x, start_y; // Start coordinates
int end_x, end_y;   // End coordinates

// Function prototypes
void init_maze();
void generate_maze();
void print_maze();
int solve_maze(int x, int y);

int main() {
  // Initialize the maze
  init_maze();

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  // Solve the maze
  if (solve_maze(start_x, start_y)) {
    printf("Solved!\n");
  } else {
    printf("No solution found.\n");
  }

  return 0;
}

void init_maze() {
  // Fill the maze with walls
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = WALL;
    }
    maze[i][MAZE_WIDTH] = '\0'; // Null terminate each row
  }

  // Set the start and end coordinates
  start_x = 0;
  start_y = 0;
  end_x = MAZE_WIDTH - 1;
  end_y = MAZE_HEIGHT - 1;

  // Create the start and end spaces
  maze[start_y][start_x] = START;
  maze[end_y][end_x] = END;
}

void generate_maze() {
  // Create a stack to keep track of our position in the maze
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int top = 0;

  // Start at the start coordinates
  int x = start_x;
  int y = start_y;

  // While we haven't reached the end
  while (!(x == end_x && y == end_y)) {
    // Push our current position onto the stack
    stack[top++] = x + y * MAZE_WIDTH;

    // Get a list of all possible moves from our current position
    int moves[4];
    int num_moves = 0;
    if (x > 0 && maze[y][x - 1] == SPACE) moves[num_moves++] = -1; // Left
    if (y > 0 && maze[y - 1][x] == SPACE) moves[num_moves++] = -MAZE_WIDTH; // Up
    if (x < MAZE_WIDTH - 1 && maze[y][x + 1] == SPACE) moves[num_moves++] = 1; // Right
    if (y < MAZE_HEIGHT - 1 && maze[y + 1][x] == SPACE) moves[num_moves++] = MAZE_WIDTH; // Down

    // If there are no possible moves, backtrack
    if (num_moves == 0) {
      top--;
      x = stack[top] % MAZE_WIDTH;
      y = stack[top] / MAZE_WIDTH;
      continue;
    }

    // Choose a random move from the list of possible moves
    int move = moves[rand() % num_moves];

    // Make the move
    x += move % MAZE_WIDTH;
    y += move / MAZE_WIDTH;

    // Create a space at our new position
    maze[y][x] = SPACE;
  }
}

void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    printf("%s\n", maze[i]);
  }
}

int solve_maze(int x, int y) {
  // If we've reached the end, we're done
  if (x == end_x && y == end_y) {
    return 1;
  }

  // Mark our current position as visited
  maze[y][x] = '+';

  // Try all possible moves from our current position
  int moves[4];
  int num_moves = 0;
  if (x > 0 && maze[y][x - 1] != WALL) moves[num_moves++] = -1; // Left
  if (y > 0 && maze[y - 1][x] != WALL) moves[num_moves++] = -MAZE_WIDTH; // Up
  if (x < MAZE_WIDTH - 1 && maze[y][x + 1] != WALL) moves[num_moves++] = 1; // Right
  if (y < MAZE_HEIGHT - 1 && maze[y + 1][x] != WALL) moves[num_moves++] = MAZE_WIDTH; // Down

  // If there are no possible moves, we're done
  if (num_moves == 0) {
    return 0;
  }

  // Try each possible move
  for (int i = 0; i < num_moves; i++) {
    int move = moves[i];

    // Make the move
    x += move % MAZE_WIDTH;
    y += move / MAZE_WIDTH;

    // Recursively call solve_maze() from our new position
    if (solve_maze(x, y)) {
      return 1;
    }

    // If we didn't find a solution from our new position, backtrack
    x -= move % MAZE_WIDTH;
    y -= move / MAZE_WIDTH;
  }

  // If we didn't find a solution from any of the possible moves, we're done
  return 0;
}