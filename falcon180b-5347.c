//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int playerX = rand() % 10;
    int playerY = rand() % 10;
    int treasureX = rand() % 10;
    int treasureY = rand() % 10;
    int map[10][10] = {0};
    map[playerX][playerY] = 1;
    map[treasureX][treasureY] = 2;
    int x, y;
    for (y = 0; y < 10; y++) {
        for (x = 0; x < 10; x++) {
            if (map[x][y] == 0) {
                map[x][y] = rand() % 3 + 1;
            }
        }
    }
    int gameWon = 0;
    while (!gameWon) {
        system("clear");
        printf("Score: %d\n", map[playerX][playerY] + map[treasureX][treasureY]);
        for (y = 0; y < 10; y++) {
            for (x = 0; x < 10; x++) {
                if (map[x][y] == 1) {
                    printf("@");
                } else if (map[x][y] == 2) {
                    printf("$");
                } else {
                    printf("%d", map[x][y]);
                }
            }
            printf("\n");
        }
        if (map[playerX][playerY] == 2) {
            gameWon = 1;
            printf("You won!\n");
        }
        char move;
        scanf(" %c", &move);
        switch (move) {
            case 'w':
                if (playerX > 0 && map[playerX - 1][playerY]!= -1) {
                    playerX--;
                }
                break;
            case's':
                if (playerX < 9 && map[playerX + 1][playerY]!= -1) {
                    playerX++;
                }
                break;
            case 'a':
                if (playerY > 0 && map[playerX][playerY - 1]!= -1) {
                    playerY--;
                }
                break;
            case 'd':
                if (playerY < 9 && map[playerX][playerY + 1]!= -1) {
                    playerY++;
                }
                break;
            default:
                printf("Invalid move.\n");
        }
        if (map[playerX][playerY] == -1) {
            gameWon = 0;
            printf("You lost.\n");
        }
    }
    return 0;
}