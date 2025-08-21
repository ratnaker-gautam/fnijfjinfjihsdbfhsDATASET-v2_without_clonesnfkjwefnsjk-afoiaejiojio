//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = (x % 2 == 0 || y % 2 == 0) ? WALL : PATH;
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    // Directions: up, down, left, right
    int directions[4][2] = { {0, -2}, {0, 2}, {-2, 0}, {2, 0} };
    int random_index;

    // Shuffle directions
    for (int i = 3; i > 0; i--) {
        random_index = rand() % (i + 1);
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[random_index][0];
        directions[i][1] = directions[random_index][1];
        directions[random_index][0] = temp[0];
        directions[random_index][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        // Check if within bounds and it's a valid path
        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[ny][nx] = PATH;
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH; // Remove the wall
            carvePath(maze, nx, ny);
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);

    // Choose a random starting point
    int startX = (rand() % (WIDTH / 2)) * 2 + 1;
    int startY = (rand() % (HEIGHT / 2)) * 2 + 1;

    carvePath(maze, startX, startY);

    printMaze(maze);
    return 0;
}