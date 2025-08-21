//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // seed random number generator with current time
    int width = 20, height = 10;
    int shipX = width / 2, shipY = height - 1;
    int shipSize = 20;
    int enemyX[5], enemyY[5];

    // initialize enemies' positions
    for (int i = 0; i < 5; i++) {
        enemyX[i] = rand() % width;
        enemyY[i] = -1; // enemy starts at the bottom of the screen
    }

    int score = 0;

    while (1) {
        printf("Score: %d\n", score);
        printf("Ship X: %d, Ship Y: %d\n", shipX, shipY);
        printf("Enemy X: ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", enemyX[i]);
        }
        printf("\nEnemy Y: ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", enemyY[i]);
        }
        printf("\n");

        // move the ship and enemies
        if (shipX < 0 || shipX >= width || shipY < 0 || shipY >= height) {
            printf("Game over!\n");
            break;
        }
        for (int i = 0; i < 5; i++) {
            if (enemyX[i] < 0 || enemyX[i] >= width || enemyY[i] < 0 || enemyY[i] >= height) {
                enemyX[i] = rand() % width;
                enemyY[i] = -1; // enemy starts at the bottom of the screen
            } else {
                if (shipX == enemyX[i] && shipY == enemyY[i]) {
                    printf("Game over!\n");
                    break;
                }
                enemyX[i]--;
                enemyY[i]++;
            }
        }
        shipX++;
        if (shipX >= width - shipSize) {
            shipX = 0;
        }
        score++;
        sleep(1);
    }

    return 0;
}