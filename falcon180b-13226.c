//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void createMaze(char maze[ROWS][COLS]);
void printMaze(const char maze[ROWS][COLS]);
void move(char maze[ROWS][COLS], int *x, int *y);

int main(void) {
    srand(time(NULL));

    char maze[ROWS][COLS];
    createMaze(maze);

    int playerX = 0;
    int playerY = 0;

    while (1) {
        system("clear");
        printMaze(maze);

        move(maze, &playerX, &playerY);

        if (playerX == COLS - 1 && playerY == ROWS - 1) {
            printf("Congratulations! You have escaped the haunted house!\n");
            break;
        }
    }

    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

void printMaze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void move(char maze[ROWS][COLS], int *x, int *y) {
    char key;
    while ((key = getchar())!= '\n') {
        switch (key) {
            case 'w':
            case 'W':
                --*y;
                break;
            case's':
            case 'S':
                ++*y;
                break;
            case 'a':
            case 'A':
                --*x;
                break;
            case 'd':
            case 'D':
                ++*x;
                break;
            default:
                break;
        }

        if (maze[*y][*x] == '.') {
            *y += *x / 2;
            *x = *x % 2? *x + 1 : *x - 1;
        } else if (maze[*y][*x] == 'E') {
            printf("You have escaped the haunted house!\n");
            exit(0);
        }
    }
}