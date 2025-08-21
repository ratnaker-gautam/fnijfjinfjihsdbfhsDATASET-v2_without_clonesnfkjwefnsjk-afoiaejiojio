//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int playerX = rand() % 100;
    int playerY = rand() % 100;
    int playerZ = rand() % 100;
    int shipX = rand() % 100;
    int shipY = rand() % 100;
    int shipZ = rand() % 100;
    int distance = 0;

    printf("You are a space adventurer, lost in the vast expanse of the universe.\n");
    printf("Your mission is to find your way back to your ship.\n");
    printf("You start at coordinates (%d, %d, %d).\n", playerX, playerY, playerZ);
    printf("Your ship is located at coordinates (%d, %d, %d).\n", shipX, shipY, shipZ);

    while (distance!= 0) {
        char move;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &move);

        switch (move) {
            case 'w':
                if (playerY > shipY) {
                    playerY--;
                    distance--;
                }
                break;
            case 'a':
                if (playerX < shipX) {
                    playerX++;
                    distance--;
                }
                break;
            case's':
                if (playerY < shipY) {
                    playerY++;
                    distance--;
                }
                break;
            case 'd':
                if (playerX > shipX) {
                    playerX--;
                    distance--;
                }
                break;
            default:
                printf("Invalid move.\n");
        }

        printf("You are now at coordinates (%d, %d, %d).\n", playerX, playerY, playerZ);
        printf("Your ship is located at coordinates (%d, %d, %d).\n", shipX, shipY, shipZ);
        printf("The distance between you and your ship is %d.\n", distance);
    }

    printf("Congratulations! You have found your way back to your ship.\n");
    return 0;
}