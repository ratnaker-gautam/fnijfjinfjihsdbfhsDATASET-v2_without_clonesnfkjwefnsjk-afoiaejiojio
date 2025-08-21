//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void drawMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS] = {0};
    int playerX = 0, playerY = 0;
    int treasureX = rand() % ROWS, treasureY = rand() % COLS;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    while (playerX!= treasureX || playerY!= treasureY) {
        drawMaze(maze);
        printf("You are at (%d, %d)\n", playerX, playerY);
        printf("The treasure is at (%d, %d)\n", treasureX, treasureY);
        printf("Enter your move (w/a/s/d): ");
        char move;
        scanf(" %c", &move);

        switch (move) {
        case 'w':
            if (playerY > 0 && maze[playerY - 1][playerX]!= 1) {
                playerY--;
            }
            break;
        case 'a':
            if (playerX > 0 && maze[playerY][playerX - 1]!= 1) {
                playerX--;
            }
            break;
        case's':
            if (playerY < ROWS - 1 && maze[playerY + 1][playerX]!= 1) {
                playerY++;
            }
            break;
        case 'd':
            if (playerX < COLS - 1 && maze[playerY][playerX + 1]!= 1) {
                playerX++;
            }
            break;
        default:
            printf("Invalid move\n");
        }
    }

    printf("Congratulations! You found the treasure!\n");

    return 0;
}