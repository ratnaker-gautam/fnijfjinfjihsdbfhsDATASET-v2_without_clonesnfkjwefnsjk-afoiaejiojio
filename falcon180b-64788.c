//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int playerX = 0;
    int playerY = 0;
    int map[10][10] = {0};

    // Initialize map with walls and doors
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == 0 || i == 9 || j == 0 || j == 9) {
                map[i][j] = 1;
            } else {
                map[i][j] = rand() % 2;
            }
        }
    }

    // Print map
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (map[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    // Player movement
    while (1) {
        system("clear");
        printf("You are in room (%d,%d)\n", playerX, playerY);
        printf("Enter your move (w/a/s/d): ");
        char move = getchar();
        getchar(); // Consume newline character

        switch (move) {
            case 'w':
                if (playerY > 0 && map[playerX][playerY - 1]!= 1) {
                    playerY--;
                }
                break;
            case 'a':
                if (playerX > 0 && map[playerX - 1][playerY]!= 1) {
                    playerX--;
                }
                break;
            case's':
                if (playerY < 9 && map[playerX][playerY + 1]!= 1) {
                    playerY++;
                }
                break;
            case 'd':
                if (playerX < 9 && map[playerX + 1][playerY]!= 1) {
                    playerX++;
                }
                break;
            default:
                printf("Invalid move.\n");
        }

        // Check if player reached exit
        if (playerX == 9 && playerY == 9) {
            printf("Congratulations! You escaped the haunted house.\n");
            return 0;
        }
    }

    return 0;
}