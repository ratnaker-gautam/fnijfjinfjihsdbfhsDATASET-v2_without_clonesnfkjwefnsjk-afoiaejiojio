//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20
#define WALL '#'
#define PATH ' '
#define START 'S'
#define EXIT 'E'

char maze[HEIGHT][WIDTH];
int playerX, playerY;

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }
}

void carvePath(int x, int y) {
    int directions[4][2] = {{2, 0}, {-2, 0}, {0, 2}, {0, -2}};
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % (4 - i);
        int tempX = directions[randIndex][0];
        int tempY = directions[randIndex][1];

        directions[randIndex][0] = directions[4 - i - 1][0];
        directions[randIndex][1] = directions[4 - i - 1][1];
        directions[4 - i - 1][0] = tempX;
        directions[4 - i - 1][1] = tempY;

        int newX = x + tempX;
        int newY = y + tempY;

        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1 && maze[newY][newX] == PATH) {
            maze[y + tempY / 2][x + tempX / 2] = PATH;
            carvePath(newX, newY);
        }
    }
}

void generateMaze() {
    initializeMaze();
    srand(time(NULL));
    carvePath(1, 1);
    maze[1][1] = START;
    maze[HEIGHT - 2][WIDTH - 2] = EXIT;
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerY && j == playerX) {
                printf("@");
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
}

bool movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (maze[newY][newX] == PATH || maze[newY][newX] == EXIT) {
            playerX = newX;
            playerY = newY;
            return maze[newY][newX] != EXIT;
        }
    }
    return true;
}

void handleInput() {
    char input;

    while (true) {
        printMaze();
        printf("Move (WASD)? ");
        scanf(" %c", &input);

        switch (input) {
            case 'w':
            case 'W':
                if (movePlayer(0, -1) == false) return; // Exit
                break;
            case 's':
            case 'S':
                if (movePlayer(0, 1) == false) return; // Exit
                break;
            case 'a':
            case 'A':
                if (movePlayer(-1, 0) == false) return; // Exit
                break;
            case 'd':
            case 'D':
                if (movePlayer(1, 0) == false) return; // Exit
                break;
            default:
                printf("Invalid input! Use W, A, S, or D.\n");
                break;
        }
    }
}

int main() {
    generateMaze();
    playerX = 1;
    playerY = 1;
    printf("Welcome to the Shape-Shifting Maze!\n");
    handleInput();
    printf("Congratulations! You've escaped the maze!\n");
    return 0;
}