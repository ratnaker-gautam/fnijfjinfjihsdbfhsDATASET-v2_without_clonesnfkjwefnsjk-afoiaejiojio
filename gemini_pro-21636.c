//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

char maze[HEIGHT][WIDTH];

void generateMaze() {
    int i, j;

    // Initialize the maze with walls
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }

    // Create a stack to store the cells that have been visited
    typedef struct {
        int x;
        int y;
    } Cell;

    Cell stack[WIDTH * HEIGHT];
    int top = 0;

    // Start at the top-left corner
    Cell start = {0, 0};
    stack[top++] = start;

    while (top > 0) {
        // Pop a cell from the stack
        Cell current = stack[--top];

        // Mark the cell as visited
        maze[current.y][current.x] = ' ';

        // Get a list of the neighboring cells
        Cell neighbors[4];
        int numNeighbors = 0;
        if (current.x > 0 && maze[current.y][current.x - 1] == '#') {
            neighbors[numNeighbors++] = (Cell){current.x - 1, current.y};
        }
        if (current.x < WIDTH - 1 && maze[current.y][current.x + 1] == '#') {
            neighbors[numNeighbors++] = (Cell){current.x + 1, current.y};
        }
        if (current.y > 0 && maze[current.y - 1][current.x] == '#') {
            neighbors[numNeighbors++] = (Cell){current.x, current.y - 1};
        }
        if (current.y < HEIGHT - 1 && maze[current.y + 1][current.x] == '#') {
            neighbors[numNeighbors++] = (Cell){current.x, current.y + 1};
        }

        // If there are no unvisited neighbors, continue
        if (numNeighbors == 0) {
            continue;
        }

        // Choose a random neighbor
        int randomIndex = rand() % numNeighbors;
        Cell neighbor = neighbors[randomIndex];

        // Push the neighbor onto the stack
        stack[top++] = neighbor;

        // Remove the wall between the current cell and the neighbor
        if (current.x == neighbor.x) {
            maze[current.y][(current.x + neighbor.x) / 2] = ' ';
        } else {
            maze[(current.y + neighbor.y) / 2][current.x] = ' ';
        }
    }
}

void printMaze() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generateMaze();
    printMaze();

    return 0;
}