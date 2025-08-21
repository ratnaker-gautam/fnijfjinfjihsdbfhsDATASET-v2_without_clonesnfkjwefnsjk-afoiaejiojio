//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Donald Knuth
// Donald Knuth's Maze Route Finder, in C

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Maze data structure
typedef struct {
    bool walls[4];     // North, east, south, west
    bool visited;      // Has this cell been visited?
} Cell;

// Maze generation algorithm
void generateMaze(Cell maze[MAZE_WIDTH][MAZE_HEIGHT]) {
    // Initialize the maze with all walls up
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j].walls[0] = true;
            maze[i][j].walls[1] = true;
            maze[i][j].walls[2] = true;
            maze[i][j].walls[3] = true;
            maze[i][j].visited = false;
        }
    }

    // Start at a random cell
    int x = rand() % MAZE_WIDTH;
    int y = rand() % MAZE_HEIGHT;

    // Recursively carve out the maze
    while (!maze[x][y].visited) {
        // Mark the current cell as visited
        maze[x][y].visited = true;

        // Randomly choose a direction to carve
        int direction = rand() % 4;

        // Carve out the wall in that direction
        if (direction == 0) {
            maze[x][y].walls[0] = false;
            maze[x][y - 1].walls[2] = false;
            y--;
        } else if (direction == 1) {
            maze[x][y].walls[1] = false;
            maze[x + 1][y].walls[3] = false;
            x++;
        } else if (direction == 2) {
            maze[x][y].walls[2] = false;
            maze[x][y + 1].walls[0] = false;
            y++;
        } else if (direction == 3) {
            maze[x][y].walls[3] = false;
            maze[x - 1][y].walls[1] = false;
            x--;
        }
    }
}

// Maze printing function
void printMaze(Cell maze[MAZE_WIDTH][MAZE_HEIGHT]) {
    // Print the top border
    printf("+");
    for (int i = 0; i < MAZE_WIDTH * 2; i++) {
        printf("-");
    }
    printf("+\n");

    // Print the maze
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        printf("| ");
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%s", maze[j][i].walls[3] ? "█" : " ");
            printf("%s", maze[j][i].walls[0] ? "▀" : " ");
        }
        printf(" |\n");
    }

    // Print the bottom border
    printf("+");
    for (int i = 0; i < MAZE_WIDTH * 2; i++) {
        printf("-");
    }
    printf("+\n");
}

// Maze pathfinding algorithm
int findPath(Cell maze[MAZE_WIDTH][MAZE_HEIGHT], int startX, int startY, int endX, int endY) {
    // Check if the starting cell is valid
    if (startX < 0 || startX > MAZE_WIDTH - 1 || startY < 0 || startY > MAZE_HEIGHT - 1 || maze[startX][startY].visited) {
        return -1;
    }

    // Check if the ending cell is valid
    if (endX < 0 || endX > MAZE_WIDTH - 1 || endY < 0 || endY > MAZE_HEIGHT - 1 || maze[endX][endY].visited) {
        return -1;
    }

    // Mark the starting cell as visited
    maze[startX][startY].visited = true;

    // Recursively find the path
    int pathLength = 1;
    if (startX == endX && startY == endY) {
        return pathLength;
    } else {
        // Check the north cell
        if (!maze[startX][startY].walls[0]) {
            pathLength += findPath(maze, startX, startY - 1, endX, endY);
        }

        // Check the east cell
        if (!maze[startX][startY].walls[1]) {
            pathLength += findPath(maze, startX + 1, startY, endX, endY);
        }

        // Check the south cell
        if (!maze[startX][startY].walls[2]) {
            pathLength += findPath(maze, startX, startY + 1, endX, endY);
        }

        // Check the west cell
        if (!maze[startX][startY].walls[3]) {
            pathLength += findPath(maze, startX - 1, startY, endX, endY);
        }
    }

    // If no path was found, return -1
    return pathLength;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the maze
    Cell maze[MAZE_WIDTH][MAZE_HEIGHT];
    generateMaze(maze);

    // Print the maze
    printf("Maze:\n");
    printMaze(maze);

    // Find the path from the starting cell to the ending cell
    int startX = 0;
    int startY = 0;
    int endX = MAZE_WIDTH - 1;
    int endY = MAZE_HEIGHT - 1;
    int pathLength = findPath(maze, startX, startY, endX, endY);

    // Print the path length
    printf("\nPath length: %d\n", pathLength);

    return 0;
}