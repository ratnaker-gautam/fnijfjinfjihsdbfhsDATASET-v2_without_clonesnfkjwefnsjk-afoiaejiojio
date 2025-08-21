//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_OBSTACLES 5

int maze[HEIGHT][WIDTH];

// Initialize the maze with walls
void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }
}

// Generate random obstacles in the maze
void generate_obstacles() {
    int count = 0;
    while (count < NUM_OBSTACLES) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (maze[x][y] == 1);
        maze[x][y] = 0;
        count++;
    }
}

// Print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    generate_obstacles();
    print_maze();

    return 0;
}