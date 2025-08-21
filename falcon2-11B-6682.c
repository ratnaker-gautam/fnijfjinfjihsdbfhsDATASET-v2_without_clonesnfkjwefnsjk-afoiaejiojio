//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize game variables
    int score = 0;
    int lives = 3;

    // Set up game window
    printf("Space Invaders Game\n");
    printf("Press any key to start\n");
    getchar();

    // Initialize alien positions
    int alienX[] = {100, 200, 300, 400, 500};
    int alienY[] = {100, 100, 200, 200, 300};

    // Initialize alien speed
    int alienSpeed = 1;

    // Set up player position
    int playerX = 300;
    int playerY = 500;

    // Set up player speed
    int playerSpeed = 1;

    // Set up alien movement
    int alienMovement = 0;

    // Set up alien shot delay
    int alienShotDelay = 0;

    // Set up player shot delay
    int playerShotDelay = 0;

    // Set up game loop
    while (lives > 0) {
        // Move player and check for collision with aliens
        if (playerX > 550) {
            playerX = 0;
            playerY = 500;
        } else if (playerX < 0) {
            playerX = 550;
            playerY = 500;
        } else {
            playerX += playerSpeed;
            if (playerY == 500) {
                printf("You have been shot! You have %d lives remaining.\n", lives);
                lives--;
            }
        }

        // Move aliens and check for collision with player
        for (int i = 0; i < 5; i++) {
            if (alienX[i] > 550) {
                alienX[i] = 0;
                alienY[i] = 100;
            } else if (alienX[i] < 0) {
                alienX[i] = 550;
                alienY[i] = 100;
            } else {
                alienX[i] += alienSpeed;
                if (alienX[i] == playerX && alienY[i] == playerY) {
                    printf("You have been shot! You have %d lives remaining.\n", lives);
                    lives--;
                }
            }
        }

        // Move alien shots and check for collision with player
        for (int i = 0; i < 5; i++) {
            if (alienShotDelay == 0) {
                alienShotDelay = rand() % 1000 + 1;
                printf("Alien shot!\n");
            } else {
                alienShotDelay--;
            }
            if (alienShotDelay == 0) {
                printf("Alien shot!\n");
                alienShotDelay = rand() % 1000 + 1;
            }
        }

        // Move player shots and check for collision with aliens
        if (playerShotDelay == 0) {
            playerShotDelay = rand() % 1000 + 1;
            printf("Player shot!\n");
        } else {
            playerShotDelay--;
        }
        if (playerShotDelay == 0) {
            printf("Player shot!\n");
            playerShotDelay = rand() % 1000 + 1;
        }

        // Check for collision between player shots and aliens
        for (int i = 0; i < 5; i++) {
            if (alienX[i] == playerX && alienY[i] == playerY) {
                printf("Alien destroyed!\n");
                score++;
            }
        }

        // Check for collision between alien shots and player
        if (alienShotDelay == 0) {
            if (playerX == alienX[0] && playerY == alienY[0]) {
                printf("Player destroyed!\n");
                lives--;
            }
        }
    }

    // End game
    if (lives == 0) {
        printf("Game over!\n");
        printf("Your score is: %d\n", score);
    }

    return 0;
}