//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], Point current) {
    int directions[4][2] = {{2, 0}, {-2, 0}, {0, 2}, {0, -2}};
    int randIndex, temp;

    // Shuffle directions
    for (int i = 3; i > 0; i--) {
        randIndex = rand() % (i + 1);
        temp = directions[i][0];
        directions[i][0] = directions[randIndex][0];
        directions[randIndex][0] = temp;
        temp = directions[i][1];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][1] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newX = current.x + directions[i][0];
        int newY = current.y + directions[i][1];

        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1 && maze[newY][newX] == WALL) {
            maze[newY][newX] = PATH; // Carve out the path
            maze[current.y + directions[i][1] / 2][current.x + directions[i][0] / 2] = PATH;
            carvePath(maze, (Point){newX, newY});
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);

    // Start carving from a random point
    Point start = {1 + 2 * (rand() % (WIDTH / 4)), 1 + 2 * (rand() % (HEIGHT / 4))};
    maze[start.y][start.x] = PATH; // Start point

    carvePath(maze, start);
    
    // Ensure the exit is available
    maze[HEIGHT - 2][WIDTH - 1] = PATH; // Exit point

    // Print the generated maze
    printMaze(maze);

    return 0;
}