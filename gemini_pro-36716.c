//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The maze dimensions
#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

// The maze data structure
int maze[MAZE_WIDTH][MAZE_HEIGHT];

// The player's position
int player_x, player_y;

// Function to initialize the maze
void initialize_maze() {
  // Set all cells to walls
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = 1;
    }
  }

  // Create the entrance
  maze[0][0] = 0;

  // Create the exit
  maze[MAZE_WIDTH - 1][MAZE_HEIGHT - 1] = 0;

  // Place the player at the entrance
  player_x = 0;
  player_y = 0;
}

// Function to print the maze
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

// Function to move the player
void move_player(int dx, int dy) {
  // Check if the move is valid
  if (maze[player_x + dx][player_y + dy] == 0) {
    // Move the player
    player_x += dx;
    player_y += dy;
  }
}

// Function to generate a maze using a depth-first search algorithm
void generate_maze() {
  // Create a stack to store the visited cells
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int top = 0;

  // Push the starting cell onto the stack
  stack[top++] = 0;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--top];

    // Get the coordinates of the cell
    int x = cell % MAZE_WIDTH;
    int y = cell / MAZE_WIDTH;

    // Mark the cell as visited
    maze[x][y] = 0;

    // Get a list of the unvisited neighbors of the cell
    int neighbors[4];
    int num_neighbors = 0;
    if (x > 0 && maze[x - 1][y] == 1) {
      neighbors[num_neighbors++] = cell - 1;
    }
    if (y > 0 && maze[x][y - 1] == 1) {
      neighbors[num_neighbors++] = cell - MAZE_WIDTH;
    }
    if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == 1) {
      neighbors[num_neighbors++] = cell + 1;
    }
    if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == 1) {
      neighbors[num_neighbors++] = cell + MAZE_WIDTH;
    }

    // If there are any unvisited neighbors, push one of them onto the stack
    if (num_neighbors > 0) {
      int next_cell = neighbors[rand() % num_neighbors];
      stack[top++] = next_cell;
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the maze
  initialize_maze();

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  // Play the game
  while (1) {
    // Get the player's input
    char input = getchar();

    // Move the player
    switch (input) {
      case 'w':
        move_player(0, -1);
        break;
      case 'a':
        move_player(-1, 0);
        break;
      case 's':
        move_player(0, 1);
        break;
      case 'd':
        move_player(1, 0);
        break;
      case 'q':
        exit(0);
        break;
    }

    // Check if the player has reached the exit
    if (player_x == MAZE_WIDTH - 1 && player_y == MAZE_HEIGHT - 1) {
      printf("You win!\n");
      break;
    }

    // Print the maze
    print_maze();
  }

  return 0;
}