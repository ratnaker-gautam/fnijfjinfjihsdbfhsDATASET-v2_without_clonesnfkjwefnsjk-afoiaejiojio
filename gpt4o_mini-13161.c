//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#';  // Walls
            } else {
                maze[y][x] = ' ';  // Spaces
            }
        }
    }
}

void createPassages(int x, int y) {
    int directions[4] = {0, 1, 2, 3};
    int temp;

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x, ny = y;

        switch (directions[i]) {
            case 0: nx += 2; break; // Move right
            case 1: ny += 2; break; // Move down
            case 2: nx -= 2; break; // Move left
            case 3: ny -= 2; break; // Move up
        }

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == ' ') {
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = ' '; // Create passage
            maze[ny][nx] = ' '; // Create space
            createPassages(nx, ny); // Recurse
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));  // Seed random number generator

    initializeMaze();
    createPassages(1, 1); // Start generation from (1, 1)

    printf("Generated Maze:\n");
    printMaze();

    return 0;
}