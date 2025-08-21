//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Size of the maze
#define MAZE_SIZE 10

// Possible directions to move in
typedef enum {
  NORTH,
  EAST,
  SOUTH,
  WEST
} Direction;

// Structure to represent a cell in the maze
typedef struct {
  int visited;
  int walls[4]; // 0 = no wall, 1 = wall
} Cell;

// Structure to represent the maze
typedef struct {
  Cell cells[MAZE_SIZE][MAZE_SIZE];
} Maze;

// Function to create a new maze
Maze* createMaze() {
  Maze* maze = malloc(sizeof(Maze));

  // Initialize all cells to unvisited and with walls
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze->cells[i][j].visited = 0;
      for (int k = 0; k < 4; k++) {
        maze->cells[i][j].walls[k] = 1;
      }
    }
  }

  return maze;
}

// Function to print the maze
void printMaze(Maze* maze) {
  // Print the top border
  printf("+");
  for (int i = 0; i < MAZE_SIZE; i++) {
    printf("---+");
  }
  printf("\n");

  // Print each row of the maze
  for (int i = 0; i < MAZE_SIZE; i++) {
    // Print the left border
    printf("|");

    // Print the cells in the row
    for (int j = 0; j < MAZE_SIZE; j++) {
      // Print the top wall of the cell
      if (maze->cells[i][j].walls[NORTH]) {
        printf("   ");
      } else {
        printf(" - ");
      }

      // Print the right wall of the cell
      if (maze->cells[i][j].walls[EAST]) {
        printf("|");
      } else {
        printf(" ");
      }
    }

    // Print the newline
    printf("\n");

    // Print the bottom wall of the row
    printf("+");
    for (int j = 0; j < MAZE_SIZE; j++) {
      if (maze->cells[i][j].walls[SOUTH]) {
        printf("---+");
      } else {
        printf("   +");
      }
    }

    // Print the newline
    printf("\n");
  }
}

// Function to generate a maze using the recursive backtracking algorithm
void generateMaze(Maze* maze) {
  // Initialize the random number generator
  srand(time(NULL));

  // Choose a starting cell
  int x = rand() % MAZE_SIZE;
  int y = rand() % MAZE_SIZE;

  // Mark the starting cell as visited
  maze->cells[x][y].visited = 1;

  // While there are still unvisited cells
  while (1) {
    // Get a list of unvisited neighbors of the current cell
    int neighbors[4];
    int numNeighbors = 0;
    for (int i = 0; i < 4; i++) {
      int nx = x + (i % 2 == 0 ? (i == 0 ? -1 : 1) : 0);
      int ny = y + (i % 2 == 1 ? (i == 1 ? -1 : 1) : 0);
      if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE && !maze->cells[nx][ny].visited) {
        neighbors[numNeighbors++] = i;
      }
    }

    // If there are no unvisited neighbors, backtrack
    if (numNeighbors == 0) {
      // Find the last visited cell
      while (1) {
        x--;
        if (x < 0) {
          x = MAZE_SIZE - 1;
          y--;
          if (y < 0) {
            return;
          }
        }
        if (maze->cells[x][y].visited) {
          break;
        }
      }
    } else {
      // Choose a random unvisited neighbor
      int neighborIndex = rand() % numNeighbors;
      int neighborDirection = neighbors[neighborIndex];

      // Remove the wall between the current cell and the neighbor
      maze->cells[x][y].walls[neighborDirection] = 0;
      if (neighborDirection == NORTH) {
        maze->cells[x][y - 1].walls[SOUTH] = 0;
      } else if (neighborDirection == EAST) {
        maze->cells[x + 1][y].walls[WEST] = 0;
      } else if (neighborDirection == SOUTH) {
        maze->cells[x][y + 1].walls[NORTH] = 0;
      } else if (neighborDirection == WEST) {
        maze->cells[x - 1][y].walls[EAST] = 0;
      }

      // Mark the neighbor as visited
      x += (neighborDirection % 2 == 0 ? (neighborDirection == 0 ? -1 : 1) : 0);
      y += (neighborDirection % 2 == 1 ? (neighborDirection == 1 ? -1 : 1) : 0);
      maze->cells[x][y].visited = 1;
    }
  }
}

// Function to solve the maze using the depth-first search algorithm
int solveMaze(Maze* maze, int x, int y) {
  // If we have reached the end of the maze, return 1
  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }

  // Mark the current cell as visited
  maze->cells[x][y].visited = 1;

  // Try all possible moves from the current cell
  for (int i = 0; i < 4; i++) {
    int nx = x + (i % 2 == 0 ? (i == 0 ? -1 : 1) : 0);
    int ny = y + (i % 2 == 1 ? (i == 1 ? -1 : 1) : 0);
    if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE && !maze->cells[nx][ny].visited && !maze->cells[x][y].walls[i]) {
      // If the move is valid, recursively call solveMaze on the next cell
      if (solveMaze(maze, nx, ny)) {
        return 1;
      }
    }
  }

  // If no valid moves were found, backtrack by marking the current cell as unvisited
  maze->cells[x][y].visited = 0;

  // Return 0 to indicate that the maze has not been solved
  return 0;
}

int main() {
  // Create a new maze
  Maze* maze = createMaze();

  // Generate the maze
  generateMaze(maze);

  // Print the maze
  printMaze(maze);

  // Solve the maze
  int solved = solveMaze(maze, 0, 0);

  // Print the result
  if (solved) {
    printf("Maze solved!\n");
  } else {
    printf("Maze not solved.\n");
  }

  // Free the maze
  free(maze);

  return 0;
}