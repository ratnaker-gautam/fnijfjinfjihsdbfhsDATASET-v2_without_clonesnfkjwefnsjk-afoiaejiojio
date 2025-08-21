//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int playerX = rand() % 10;
    int playerY = rand() % 10;
    int spaceshipX = rand() % 10;
    int spaceshipY = rand() % 10;
    int asteroidX = rand() % 10;
    int asteroidY = rand() % 10;
    int gameOver = 0;

    while (!gameOver) {
        system("clear");
        printf("     ");
        for (int i = 0; i < 10; i++) {
            printf("%d", i);
        }
        printf("\n");

        for (int i = 0; i < 10; i++) {
            printf("%d", i);
            for (int j = 0; j < 10; j++) {
                if (i == playerX && j == playerY) {
                    printf("@");
                } else if (i == spaceshipX && j == spaceshipY) {
                    printf("S");
                } else if (i == asteroidX && j == asteroidY) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        int move = rand() % 4;
        switch (move) {
            case 0:
                spaceshipX--;
                break;
            case 1:
                spaceshipX++;
                break;
            case 2:
                spaceshipY--;
                break;
            case 3:
                spaceshipY++;
                break;
            default:
                break;
        }

        if (spaceshipX == playerX && spaceshipY == playerY) {
            gameOver = 1;
            printf("Game Over! You have been captured by the spaceship!\n");
        } else if (asteroidX == playerX && asteroidY == playerY) {
            gameOver = 1;
            printf("Game Over! You have been hit by an asteroid!\n");
        }

        if (spaceshipX < 0 || spaceshipX >= 10 || spaceshipY < 0 || spaceshipY >= 10) {
            spaceshipX = rand() % 10;
            spaceshipY = rand() % 10;
        }

        if (asteroidX < 0 || asteroidX >= 10 || asteroidY < 0 || asteroidY >= 10) {
            asteroidX = rand() % 10;
            asteroidY = rand() % 10;
        }
    }

    return 0;
}