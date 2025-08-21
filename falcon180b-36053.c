//Falcon-180B DATASET v1.0 Category: Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int x, y, playerX, playerY, exitX, exitY;
    char maze[21][41];

    for (y = 0; y < 21; y++) {
        for (x = 0; x < 41; x++) {
            if ((y == 0 || y == 20) || (x == 0 || x == 40)) {
                maze[y][x] = '#';
            } else {
                maze[y][x] = rand() % 2? '.' : '*';
            }
        }
    }

    playerX = rand() % 40 + 1;
    playerY = rand() % 20 + 1;
    exitX = rand() % 40 + 1;
    exitY = rand() % 20 + 1;

    maze[playerY][playerX] = '@';
    maze[exitY][exitX] = 'E';

    int gameOver = 0;
    while (!gameOver) {
        system("clear");
        for (y = 0; y < 21; y++) {
            for (x = 0; x < 41; x++) {
                printf("%c", maze[y][x]);
            }
            printf("\n");
        }
        if (playerX == exitX && playerY == exitY) {
            gameOver = 1;
            printf("\nCongratulations! You have escaped the surreal maze.\n");
        }
        char move;
        scanf("%c", &move);
        switch (move) {
            case 'w':
                if (playerY > 1 && maze[playerY - 2][playerX]!= '#') {
                    playerY--;
                }
                break;
            case's':
                if (playerY < 19 && maze[playerY + 2][playerX]!= '#') {
                    playerY++;
                }
                break;
            case 'a':
                if (playerX > 1 && maze[playerY][playerX - 2]!= '#') {
                    playerX--;
                }
                break;
            case 'd':
                if (playerX < 39 && maze[playerY][playerX + 2]!= '#') {
                    playerX++;
                }
                break;
            default:
                printf("Invalid move. Use w, a, s, or d.\n");
        }
        if (maze[playerY][playerX] == '#') {
            gameOver = 1;
            printf("\nGame over. You hit a wall.\n");
        }
    }

    return 0;
}