//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAZE_WIDTH  80
#define MAZE_HEIGHT 25

#define WALL '#'
#define FLOOR '.'

char maze[MAZE_HEIGHT][MAZE_WIDTH];
int visited[MAZE_HEIGHT][MAZE_WIDTH];

void generate_maze();
void print_maze();

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();

    return 0;
}

void generate_maze() {
    // Initialize the maze and visited arrays
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            maze[i][j] = WALL;
            visited[i][j] = 0;
        }
    }

    // Generate the maze using a recursive backtracker algorithm
    int x = rand() % MAZE_WIDTH;
    int y = rand() % MAZE_HEIGHT;
    visited[y][x] = 1;

    while (1) {
        // Find all unvisited neighbors of the current cell
        int neighbors[4][2];
        int num_neighbors = 0;
        if (y > 0 && !visited[y - 1][x]) { // Up
            neighbors[num_neighbors][0] = y - 1;
            neighbors[num_neighbors][1] = x;
            num_neighbors++;
        }
        if (x < MAZE_WIDTH - 1 && !visited[y][x + 1]) { // Right
            neighbors[num_neighbors][0] = y;
            neighbors[num_neighbors][1] = x + 1;
            num_neighbors++;
        }
        if (y < MAZE_HEIGHT - 1 && !visited[y + 1][x]) { // Down
            neighbors[num_neighbors][0] = y + 1;
            neighbors[num_neighbors][1] = x;
            num_neighbors++;
        }
        if (x > 0 && !visited[y][x - 1]) { // Left
            neighbors[num_neighbors][0] = y;
            neighbors[num_neighbors][1] = x - 1;
            num_neighbors++;
        }

        // If there are no unvisited neighbors, backtrack
        if (num_neighbors == 0) {
            break;
        }

        // Choose a random unvisited neighbor
        int neighbor = rand() % num_neighbors;
        int new_y = neighbors[neighbor][0];
        int new_x = neighbors[neighbor][1];

        // Remove the wall between the current cell and the chosen neighbor
        maze[y][x] = FLOOR;
        maze[(y + new_y) / 2][(x + new_x) / 2] = FLOOR;

        // Mark the chosen neighbor as visited and continue generating the maze
        visited[new_y][new_x] = 1;
        y = new_y;
        x = new_x;
    }
}

void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}