//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

void initMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = (i % 2 == 0 || j % 2 == 0) ? '#' : ' '; // Initialize walls
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    // Direction vectors representing N, S, E, W
    int dx[] = { -2, 2, 0, 0 };
    int dy[] = { 0, 0, 2, -2 };

    // Shuffle the directions to create a random maze
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tempX = dx[i];
        dx[i] = dx[r];
        dx[r] = tempX;
        int tempY = dy[i];
        dy[i] = dy[r];
        dy[r] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx > 0 && ny > 0 && nx < HEIGHT && ny < WIDTH && maze[nx][ny] == ' ') {
            maze[nx][ny] = ' ';
            maze[x + dx[i] / 2][y + dy[i] / 2] = ' '; // Carve the path
            carvePath(maze, nx, ny);
        }
    }
}

void createMaze(char maze[HEIGHT][WIDTH]) {
    srand(time(NULL));
    initMaze(maze);
    carvePath(maze, 1, 1);
}

int main() {
    char maze[HEIGHT][WIDTH];
    createMaze(maze);

    // Start presenting our tale of love
    printf("In this maze, dear friends, we find our fate,\n");
    printf("Where shadows dance, and lovers correspond.\n\n");
    printMaze(maze);

    printf("\nIn yon winding paths, where hope may elate,\n");
    printf("The tale of Romeo and Juliet is born.\n");
    printf("Through walls and heartache, let their love be sworn.\n\n");

    printf("What perils await in the darkness so deep,\n");
    printf("As they seek each other, their vows to keep?\n");

    return 0;
}