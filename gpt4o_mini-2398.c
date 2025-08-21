//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define VISITED '.'

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL; // Walls at even coordinates
            } else {
                maze[y][x] = PATH; // Paths at odd coordinates
            }
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[4] = {2, -2, 0, 0}; // Direction for x-axis
    int dy[4] = {0, 0, 2, -2}; // Direction for y-axis
    int randOrder[4] = {0, 1, 2, 3};

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = randOrder[i];
        randOrder[i] = randOrder[j];
        randOrder[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = randOrder[i];
        int nx = x + dx[dir];
        int ny = y + dy[dir];

        if (nx > 0 && ny > 0 && nx < WIDTH - 1 && ny < HEIGHT - 1 && maze[ny][nx] == PATH) {
            maze[y + dy[dir] / 2][x + dx[dir] / 2] = PATH; // Break the wall
            generateMaze(maze, nx, ny);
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

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL));
    
    initializeMaze(maze);
    generateMaze(maze, 1, 1);

    printf("Elementary, dear Watson! Behold the misstated labyrinth of cunning design:\n\n");
    printMaze(maze);
    
    return 0;
}