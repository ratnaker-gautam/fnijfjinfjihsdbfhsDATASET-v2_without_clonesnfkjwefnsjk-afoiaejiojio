//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int i, j, k, x, y, w, h, score;
    int Alien[10], ShipX[10], ShipY[10], AlienX[10], AlienY[10], X[10], Y[10], GameOver;

    srand(time(NULL));

    // Initialize the game variables
    for (i = 0; i < 10; i++) {
        Alien[i] = rand() % 100;
        ShipX[i] = rand() % 1000;
        ShipY[i] = rand() % 800;
        AlienX[i] = rand() % 1000;
        AlienY[i] = rand() % 800;
    }
    X[0] = 50;
    Y[0] = 400;
    w = 10;
    h = 10;
    score = 0;
    GameOver = 0;

    // Game Loop
    while (GameOver == 0) {
        for (i = 0; i < 10; i++) {
            // Print the current Alien positions
            printf("Alien %d: (%d, %d)\n", i + 1, AlienX[i], AlienY[i]);
            printf("Ship %d: (%d, %d)\n", i + 1, ShipX[i], ShipY[i]);

            // Move the ship
            if (X[i] < 800 && Y[i] < 800 && X[i] > 0 && Y[i] > 0) {
                if (Y[i] <= AlienY[i]) {
                    Y[i] += 5;
                }
                if (Y[i] >= AlienY[i]) {
                    Y[i] -= 5;
                }
                if (X[i] <= AlienX[i]) {
                    X[i] += 5;
                }
                if (X[i] >= AlienX[i]) {
                    X[i] -= 5;
                }
            }

            // Move the Alien
            if (AlienX[i] < 800 && AlienY[i] < 800 && AlienX[i] > 0 && AlienY[i] > 0) {
                if (Y[i] <= AlienY[i]) {
                    AlienY[i] += 5;
                }
                if (Y[i] >= AlienY[i]) {
                    AlienY[i] -= 5;
                }
                if (X[i] <= AlienX[i]) {
                    AlienX[i] += 5;
                }
                if (X[i] >= AlienX[i]) {
                    AlienX[i] -= 5;
                }
            }

            // Check if the Alien and Ship collide
            if (AlienX[i] <= ShipX[i] && ShipX[i] <= AlienX[i] + 10 && AlienY[i] <= ShipY[i] + 10 && ShipY[i] <= AlienY[i] + 10) {
                printf("Collision Detected!\n");
                GameOver = 1;
                break;
            }

            // Print the score
            printf("Score: %d\n", score);
        }

        // Sleep for 50 milliseconds to give the user time to see the Alien movement
        sleep(50);
    }

    // Print the final score
    printf("Game Over! Score: %d\n", score);
    return 0;
}