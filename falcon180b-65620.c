//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 21
#define WIDTH 41
#define START_X 0
#define START_Y 0
#define END_X WIDTH-1
#define END_Y HEIGHT-1

void generateMaze(char maze[HEIGHT][WIDTH]);
void printMaze(char maze[HEIGHT][WIDTH]);
void solveMaze(char maze[HEIGHT][WIDTH], int x, int y);

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze, START_X, START_Y);
    return 0;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    maze[0][0] = '.';
    maze[HEIGHT-1][WIDTH-1] = '.';
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void solveMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int i, j;
    if (x == END_X && y == END_Y) {
        printf("You won!\n");
        return;
    }
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || maze[y][x] == '#') {
        return;
    }
    maze[y][x] = '.';
    solveMaze(maze, x, y-1);
    solveMaze(maze, x+1, y);
    solveMaze(maze, x, y+1);
}