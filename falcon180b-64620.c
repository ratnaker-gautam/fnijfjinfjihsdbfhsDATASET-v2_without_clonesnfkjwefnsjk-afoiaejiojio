//Falcon-180B DATASET v1.0 Category: Educational ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS] = {0};
    int playerX = 0, playerY = 0, score = 0;
    int gameOver = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    while (!gameOver) {
        system("clear");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (maze[i][j] == 0) {
                    printf("\033[1;32m ");
                } else {
                    printf("\033[1;31m ");
                }
            }
            printf("\n");
        }

        printf("\033[1;34mScore: %d\033[0m\n", score);
        printf("\033[1;34mPress 'w' to move up, 'a' to move left,'s' to move down, 'd' to move right.\033[0m\n");

        char input = getchar();

        switch (input) {
            case 'w':
                if (playerY > 0 && maze[playerY - 1][playerX] == 0) {
                    playerY--;
                    score++;
                }
                break;
            case 'a':
                if (playerX > 0 && maze[playerY][playerX - 1] == 0) {
                    playerX--;
                    score++;
                }
                break;
            case's':
                if (playerY < ROWS - 1 && maze[playerY + 1][playerX] == 0) {
                    playerY++;
                    score++;
                }
                break;
            case 'd':
                if (playerX < COLS - 1 && maze[playerY][playerX + 1] == 0) {
                    playerX++;
                    score++;
                }
                break;
            default:
                break;
        }

        if (playerX == COLS - 1 && playerY == ROWS - 1) {
            gameOver = 1;
        } else if (maze[playerY][playerX] == 1) {
            gameOver = 1;
        }
    }

    return 0;
}