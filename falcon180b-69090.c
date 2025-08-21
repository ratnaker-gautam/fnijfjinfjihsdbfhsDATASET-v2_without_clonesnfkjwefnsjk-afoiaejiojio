//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int playerX = rand() % 20 + 1;
    int playerY = rand() % 10 + 1;
    int treasureX = rand() % 20 + 1;
    int treasureY = rand() % 10 + 1;

    char map[20][10];
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == playerX && j == playerY) {
                map[i][j] = 'P';
            } else if (i == treasureX && j == treasureY) {
                map[i][j] = 'T';
            } else {
                map[i][j] = '.';
            }
        }
    }

    while (1) {
        system("clear");
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                if (playerY > 1 && map[playerX][playerY - 2]!= '#') {
                    playerY--;
                }
                break;
            case's':
                if (playerY < 9 && map[playerX][playerY + 2]!= '#') {
                    playerY++;
                }
                break;
            case 'a':
                if (playerX > 1 && map[playerX - 2][playerY]!= '#') {
                    playerX--;
                }
                break;
            case 'd':
                if (playerX < 19 && map[playerX + 2][playerY]!= '#') {
                    playerX++;
                }
                break;
            default:
                break;
        }

        if (playerX == treasureX && playerY == treasureY) {
            printf("Congratulations! You found the treasure!\n");
            break;
        }
    }

    return 0;
}