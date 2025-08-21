//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int playerX = 0;
    int playerY = 0;
    int map[10][10] = {0}; // 0 = wall, 1 = path

    int numRooms = rand() % 5 + 5;
    for (int i = 0; i < numRooms; i++) {
        int roomX = rand() % 10;
        int roomY = rand() % 10;
        while (map[roomX][roomY]!= 0) {
            roomX = rand() % 10;
            roomY = rand() % 10;
        }
        map[roomX][roomY] = 1;
    }

    while (1) {
        system("clear");
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (map[i][j] == 0) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("You are at (%d,%d)\n", playerX, playerY);

        char move;
        scanf("%c", &move);

        switch (move) {
            case 'w':
                if (playerY > 0 && map[playerX][playerY - 1] == 1) {
                    playerY--;
                }
                break;
            case's':
                if (playerY < 9 && map[playerX][playerY + 1] == 1) {
                    playerY++;
                }
                break;
            case 'a':
                if (playerX > 0 && map[playerX - 1][playerY] == 1) {
                    playerX--;
                }
                break;
            case 'd':
                if (playerX < 9 && map[playerX + 1][playerY] == 1) {
                    playerX++;
                }
                break;
            default:
                printf("Invalid move\n");
        }
    }

    return 0;
}