//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int visited;
    int walls[4]; // Up, Down, Left, Right
} Cell;

Cell maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x].visited = 0;
            for (int d = 0; d < 4; d++) {
                maze[y][x].walls[d] = 1; // Start with all walls
            }
        }
    }
}

void removeWall(int x1, int y1, int x2, int y2) {
    if (x1 == x2) { // Same column
        if (y1 < y2) {
            maze[y1][x1].walls[1] = 0; // Remove down wall
            maze[y2][x2].walls[0] = 0; // Remove up wall
        } else {
            maze[y1][x1].walls[0] = 0; // Remove up wall
            maze[y2][x2].walls[1] = 0; // Remove down wall
        }
    } else { // Same row
        if (x1 < x2) {
            maze[y1][x1].walls[3] = 0; // Remove right wall
            maze[y2][x2].walls[2] = 0; // Remove left wall
        } else {
            maze[y1][x1].walls[2] = 0; // Remove left wall
            maze[y2][x2].walls[3] = 0; // Remove right wall
        }
    }
}

void generateMaze(int x, int y) {
    maze[y][x].visited = 1;

    // Directions: up, down, left, right
    Point directions[4] = {
        {0, -1}, // Up
        {0, 1},  // Down
        {-1, 0}, // Left
        {1, 0}   // Right
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[r];
        directions[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i].x;
        int ny = y + directions[i].y;

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !maze[ny][nx].visited) {
            removeWall(x, y, nx, ny);
            generateMaze(nx, ny);
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x].walls[0]) printf("##");
            else printf("# ");

            if (maze[y][x].walls[3]) printf("##");
            else printf("  ");
        }
        printf("#\n");

        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x].walls[2]) printf("##");
            else printf("  ");

            printf(" ");
        }
        printf("#\n");
    }

    for (int x = 0; x < WIDTH; x++) {
        printf("##");
    }
    printf("#\n");
}

int main() {
    srand(time(NULL));
    initializeMaze();
    generateMaze(0, 0);
    printMaze();

    return 0;
}