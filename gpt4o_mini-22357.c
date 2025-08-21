//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21   // Width of the maze (must be odd)
#define HEIGHT 21  // Height of the maze (must be odd)

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

Point directions[] = {
    {0, 2}, {2, 0}, {0, -2}, {-2, 0}  // Up, Right, Down, Left
};

void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);
int isInBounds(int x, int y);

int main() {
    char maze[HEIGHT][WIDTH];
    
    initializeMaze(maze);
    srand(time(NULL));
    generateMaze(maze, 1, 1);
    printMaze(maze);

    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;  // Fill the maze with walls
        }
    }
}

int isInBounds(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    maze[y][x] = PATH;  // Mark the current point as a path

    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i].x;
        int newY = y + directions[i].y;

        if (isInBounds(newX, newY) && maze[newY][newX] == WALL) {
            // Create a passage by removing the wall
            maze[y + (newY - y) / 2][x + (newX - x) / 2] = PATH;
            generateMaze(maze, newX, newY);  // Recurse
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    printf("\nHere lies the maze of wonders:\n");
    printf("###############################\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    printf("###############################\n");
}