//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;
    char direction;
} Path;

char maze[HEIGHT][WIDTH];
Path path[HEIGHT * WIDTH];
int path_length = 0;

void initializeMaze() {
    // Fill the maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = (x % 2 == 0 || y % 2 == 0) ? '#' : ' ';
        }
    }
}

void displayMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int isValid(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && maze[y][x] == ' ');
}

void carveMaze(int x, int y) {
    int directions[4][2] = { { -2, 0 }, { 2, 0 }, { 0, -2 }, { 0, 2 } };
    int dir_count = 4;
    int randomDir;

    // Shuffle directions
    for (int i = 0; i < dir_count; i++) {
        randomDir = rand() % dir_count;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[randomDir][0];
        directions[i][1] = directions[randomDir][1];
        directions[randomDir][0] = temp[0];
        directions[randomDir][1] = temp[1];
    }

    for (int i = 0; i < dir_count; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (isValid(nx, ny)) {
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = ' '; // Carve out a passage
            carveMaze(nx, ny); // Recursively carve
        }
    }
}

int main() {
    srand(time(NULL));

    initializeMaze();
    maze[1][1] = ' '; // Start point
    carveMaze(1, 1);  // Start carving from the starting point

    maze[HEIGHT - 2][WIDTH - 2] = ' '; // Exit point

    printf("Welcome to the curiosity-inducing maze!\n");
    displayMaze();

    return 0;
}