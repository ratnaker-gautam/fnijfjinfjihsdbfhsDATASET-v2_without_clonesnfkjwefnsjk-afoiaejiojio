//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generateMaze(char maze[SIZE][SIZE]) {
    int x, y;
    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[SIZE - 1][SIZE - 1] = 'E';
}

void printMaze(char maze[SIZE][SIZE]) {
    int x, y;
    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    return (x == SIZE - 1 && y == SIZE - 1);
}

void solveMaze(char maze[SIZE][SIZE]) {
    int x = 0, y = 0;
    while (!checkExit(x, y)) {
        if (maze[x][y] == '.') {
            maze[x][y] = '*';
            if (y > 0 && maze[x][y - 1] == '.')
                y--;
            else if (y < SIZE - 1 && maze[x][y + 1] == '.')
                y++;
            else if (x > 0 && maze[x - 1][y] == '.')
                x--;
            else if (x < SIZE - 1 && maze[x + 1][y] == '.')
                x++;
        } else {
            if (y > 0 && maze[x][y - 1] == '.')
                y--;
            else if (y < SIZE - 1 && maze[x][y + 1] == '.')
                y++;
            else if (x > 0 && maze[x - 1][y] == '.')
                x--;
            else if (x < SIZE - 1 && maze[x + 1][y] == '.')
                x++;
        }
    }
}

int main() {
    srand(time(NULL));
    char maze[SIZE][SIZE];
    generateMaze(maze);

    printf("Sherlock Holmes is solving the maze:\n");
    printMaze(maze);

    solveMaze(maze);

    printf("\nMaze solved:\n");
    printMaze(maze);

    return 0;
}