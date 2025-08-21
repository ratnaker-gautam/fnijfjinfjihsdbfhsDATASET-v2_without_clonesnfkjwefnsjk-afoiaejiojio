//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define ROWS 5
#define COLS 5

typedef struct {
    int x;
    int y;
} Coord;

int main() {
    srand(time(NULL));

    int maze[HEIGHT][WIDTH];
    Coord current;
    Coord neighbors[4];
    int num_neighbors = 0;

    // Initialize maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 0;
        }
    }

    // Set starting point
    current.x = rand() % WIDTH;
    current.y = rand() % HEIGHT;
    maze[current.y][current.x] = 1;

    while (num_neighbors > 0) {
        // Generate random neighbors
        for (int i = 0; i < 4; i++) {
            neighbors[i].x = current.x + (rand() % 3) - 1;
            neighbors[i].y = current.y + (rand() % 3) - 1;

            // Check if neighbor is valid
            if (neighbors[i].x >= 0 && neighbors[i].x < WIDTH &&
                neighbors[i].y >= 0 && neighbors[i].y < HEIGHT &&
                maze[neighbors[i].y][neighbors[i].x] == 0) {
                num_neighbors++;
            }
        }

        // Select random neighbor
        int idx = rand() % num_neighbors;

        // Set current point to neighbor
        current.x = neighbors[idx].x;
        current.y = neighbors[idx].y;

        // Set current point to 1 in maze
        maze[current.y][current.x] = 1;

        // Print maze
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%d ", maze[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}