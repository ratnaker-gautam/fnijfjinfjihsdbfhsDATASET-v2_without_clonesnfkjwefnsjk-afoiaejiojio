//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initializeMaze(int maze[HEIGHT][WIDTH]);
void generateMaze(int x, int y, int maze[HEIGHT][WIDTH]);
void drawMaze(int maze[HEIGHT][WIDTH]);
void carvePath(int maze[HEIGHT][WIDTH], int x, int y);
int isPassable(int maze[HEIGHT][WIDTH], int x, int y);

int main() {
    int maze[HEIGHT][WIDTH];

    srand(time(NULL));

    initializeMaze(maze);
    generateMaze(1, 1, maze);
    drawMaze(maze);

    return 0;
}

void initializeMaze(int maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Fill the maze with walls
            maze[i][j] = 1;
        }
    }
}

void generateMaze(int x, int y, int maze[HEIGHT][WIDTH]) {
    int directions[4] = {0, 1, 2, 3}; // North, South, East, West
    // Shuffle directions for random movement
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[r];
        directions[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x, ny = y;

        switch (directions[i]) {
            case 0: ny -= 2; break; // North
            case 1: ny += 2; break; // South
            case 2: nx += 2; break; // East
            case 3: nx -= 2; break; // West
        }

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && isPassable(maze, nx, ny)) {
            carvePath(maze, nx, ny);
            generateMaze(nx, ny, maze);
        }
    }
}

void carvePath(int maze[HEIGHT][WIDTH], int x, int y) {
    maze[y][x] = 0; // Set cell to path
    // Carve a path to the next cell
    maze[y - (y % 2)][x] = 0;
}

int isPassable(int maze[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    int directions[4][2] = {{0, -2}, {0, 2}, {2, 0}, {-2, 0}}; // North, South, East, West

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 0) {
            count++;
        }
    }
    // We can carve if three out of four neighbors are walls
    return count <= 1;
}

void drawMaze(int maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}