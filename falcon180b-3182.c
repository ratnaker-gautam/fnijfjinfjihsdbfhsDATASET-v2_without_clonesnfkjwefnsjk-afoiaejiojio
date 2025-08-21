//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int playerX = rand() % 10;
    int playerY = rand() % 10;
    int shipX = rand() % 10;
    int shipY = rand() % 10;

    char map[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == playerX && j == playerY) {
                map[i][j] = '@';
            } else if (i == shipX && j == shipY) {
                map[i][j] = 'S';
            } else {
                map[i][j] = '.';
            }
        }
    }

    int score = 0;
    while (1) {
        system("clear");
        printf("Score: %d\n", score);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }
        printf("\nPress any key to continue...");
        getchar();

        int dx = 0;
        int dy = 0;
        if (playerX < shipX) {
            dx = 1;
        } else if (playerX > shipX) {
            dx = -1;
        }
        if (playerY < shipY) {
            dy = 1;
        } else if (playerY > shipY) {
            dy = -1;
        }

        if (dx!= 0 || dy!= 0) {
            playerX += dx;
            playerY += dy;

            if (playerX < 0 || playerX >= 10 || playerY < 0 || playerY >= 10) {
                printf("You fell off the map!\n");
                break;
            }

            if (map[playerX][playerY] == 'S') {
                printf("You found the spaceship!\n");
                score += 100;
            } else if (map[playerX][playerY] == '*') {
                printf("You found a treasure!\n");
                score += 50;
            }
        }
    }

    return 0;
}