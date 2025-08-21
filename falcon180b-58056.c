//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generateMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int checkExit(int x, int y);
void solveMaze(char maze[ROWS][COLS]);

int main() {
    srand(time(0));
    char maze[ROWS][COLS];

    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze);

    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    int x, y;

    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }

    // Set start and exit points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

void printMaze(char maze[ROWS][COLS]) {
    int x, y;

    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    if (x == COLS - 1 && y == ROWS - 1) {
        return 1;
    }
    return 0;
}

void solveMaze(char maze[ROWS][COLS]) {
    int x = 0, y = 0;

    while (!checkExit(x, y)) {
        if (maze[x][y] == '.') {
            maze[x][y] = '*';
            if (y + 1 < COLS && maze[x][y + 1] == '.') {
                y++;
            } else if (x + 1 < ROWS && maze[x + 1][y] == '.') {
                x++;
            } else if (y - 1 >= 0 && maze[x][y - 1] == '.') {
                y--;
            } else if (x - 1 >= 0 && maze[x - 1][y] == '.') {
                x--;
            }
        } else if (maze[x][y] == 'E') {
            printf("Congratulations! You have reached the exit!\n");
            break;
        }
    }
}