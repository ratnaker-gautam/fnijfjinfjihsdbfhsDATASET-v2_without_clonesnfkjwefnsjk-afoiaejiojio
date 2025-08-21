//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAZE_WIDTH 100
#define MAZE_HEIGHT 100

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a path.
char maze[MAZE_WIDTH][MAZE_HEIGHT];

// This function initializes the maze to be all walls.
void init_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j] = '#';
        }
    }
}

// This function generates a maze using the recursive backtracker algorithm.
void generate_maze() {
    // Start at the top-left corner of the maze.
    int x = 0;
    int y = 0;

    // Mark the current cell as a path.
    maze[x][y] = ' ';

    // While there are still unvisited cells, keep generating the maze.
    while (1) {
        // Get a list of all the unvisited neighbors of the current cell.
        int unvisited_neighbors[4];
        int num_unvisited_neighbors = 0;
        if (x > 0 && maze[x - 1][y] == '#') {
            unvisited_neighbors[num_unvisited_neighbors++] = 0;
        }
        if (y > 0 && maze[x][y - 1] == '#') {
            unvisited_neighbors[num_unvisited_neighbors++] = 1;
        }
        if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == '#') {
            unvisited_neighbors[num_unvisited_neighbors++] = 2;
        }
        if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == '#') {
            unvisited_neighbors[num_unvisited_neighbors++] = 3;
        }

        // If there are no unvisited neighbors, then we're done.
        if (num_unvisited_neighbors == 0) {
            break;
        }

        // Choose a random unvisited neighbor.
        int random_neighbor = rand() % num_unvisited_neighbors;
        int neighbor_x = x;
        int neighbor_y = y;
        switch (unvisited_neighbors[random_neighbor]) {
            case 0:
                neighbor_x--;
                break;
            case 1:
                neighbor_y--;
                break;
            case 2:
                neighbor_x++;
                break;
            case 3:
                neighbor_y++;
                break;
        }

        // Mark the neighbor cell as a path.
        maze[neighbor_x][neighbor_y] = ' ';

        // Remove the neighbor from the list of unvisited neighbors.
        for (int i = random_neighbor; i < num_unvisited_neighbors - 1; i++) {
            unvisited_neighbors[i] = unvisited_neighbors[i + 1];
        }
        num_unvisited_neighbors--;

        // Move to the neighbor cell.
        x = neighbor_x;
        y = neighbor_y;
    }
}

// This function prints the maze to the console.
void print_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Initialize the maze.
    init_maze();

    // Generate the maze.
    generate_maze();

    // Print the maze.
    print_maze();

    return 0;
}