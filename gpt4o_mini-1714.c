//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define VISITED '.'

typedef struct {
    int x, y;
} Point;

// Function prototypes
void initMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], Point start);
void displayMaze(char maze[HEIGHT][WIDTH]);
int isWithinBounds(int x, int y);
int isVisited(char maze[HEIGHT][WIDTH], int x, int y);
int isPath(char maze[HEIGHT][WIDTH], int x, int y);
int carvePath(char maze[HEIGHT][WIDTH], int x, int y);

int main() {
    char maze[HEIGHT][WIDTH];
    Point start = {1, 1};

    printf("In a world of walls and whispers,\n");
    printf("We dream with hearts that wander...\n");
    printf("Let's forge a maze of love and mystery!\n");

    initMaze(maze);
    generateMaze(maze, start);
    displayMaze(maze);

    printf("A path has been revealed, where souls may meet...\n");
    return 0;
}

void initMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], Point start) {
    srand(time(NULL));
    carvePath(maze, start.x, start.y);
}

int carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    if (!isWithinBounds(x, y) || isVisited(maze, x, y)) {
        return 0;
    }

    maze[y][x] = VISITED;

    // Randomly order directions to create a romantic sense of spontaneity
    Point directions[4] = {
        {1, 0},   // Right
        {0, 1},   // Down
        {-1, 0},  // Left
        {0, -1}   // Up
    };
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i].x * 2;
        int ny = y + directions[i].y * 2;

        if (isWithinBounds(nx, ny) && isPath(maze, nx, ny)) {
            maze[y + directions[i].y][x + directions[i].x] = PATH; // Carve the wall
            carvePath(maze, nx, ny);
        }
    }

    return 1;
}

int isWithinBounds(int x, int y) {
    return x > 0 && x < WIDTH && y > 0 && y < HEIGHT;
}

int isVisited(char maze[HEIGHT][WIDTH], int x, int y) {
    return maze[y][x] == VISITED;
}

int isPath(char maze[HEIGHT][WIDTH], int x, int y) {
    return maze[y][x] == WALL;
}

void displayMaze(char maze[HEIGHT][WIDTH]) {
    printf("\nHere lies the enchanting labyrinth:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}