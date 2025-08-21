//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

void generateMaze(char maze[SIZE][SIZE], int x, int y) {
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int count = 0;

    maze[y][x] = 'S';

    while (count < SIZE * SIZE - 1) {
        int choice = rand() % 4;
        int nx = x + dir[choice][0];
        int ny = y + dir[choice][1];

        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && maze[ny][nx] == '#') {
            maze[ny][nx] = '.';
            maze[y][x] = '.';
            x = nx;
            y = ny;
            count++;
        }
    }

    maze[y][x] = 'E';
}

void printMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[SIZE][SIZE];
    int startX, startY, endX, endY;

    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            maze[i][j] = '#';
        }
    }

    generateMaze(maze, 0, 0);

    printf("Maze generated:\n");
    printMaze(maze);

    printf("Enter starting coordinates (x y): ");
    scanf("%d %d", &startX, &startY);

    printf("Enter ending coordinates (x y): ");
    scanf("%d %d", &endX, &endY);

    if (maze[endX][endY] == 'E') {
        printf("Goal reached!\n");
    } else {
        printf("Goal not reached.\n");
    }

    return 0;
}