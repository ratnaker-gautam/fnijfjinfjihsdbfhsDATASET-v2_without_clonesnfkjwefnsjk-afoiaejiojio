//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int playerX = rand() % 10 + 1;
    int playerY = rand() % 10 + 1;
    int playerSpeed = rand() % 5 + 1;
    int playerScore = 0;
    int playerLives = 3;
    int enemyX[3] = {0};
    int enemyY[3] = {0};
    int enemySpeed[3] = {0};
    int enemyScore[3] = {0};
    char gameOver = 0;

    for(int i=0; i<3; i++) {
        enemyX[i] = rand() % 10 + 1;
        enemyY[i] = rand() % 10 + 1;
        enemySpeed[i] = rand() % 5 + 1;
        enemyScore[i] = rand() % 10 + 1;
    }

    while(!gameOver) {
        system("clear");
        printf("Player X: %d\nPlayer Y: %d\nPlayer Score: %d\nPlayer Lives: %d\n", playerX, playerY, playerScore, playerLives);
        for(int i=0; i<3; i++) {
            printf("Enemy %d X: %d\nEnemy %d Y: %d\nEnemy %d Score: %d\n", i+1, enemyX[i], i+1, enemyY[i], i+1, enemyScore[i]);
        }
        printf("\n");

        for(int i=0; i<3; i++) {
            if(enemyX[i] == playerX && enemyY[i] == playerY) {
                playerLives--;
                printf("You have been hit by Enemy %d! Lives left: %d\n", i+1, playerLives);
                if(playerLives == 0) {
                    gameOver = 1;
                }
            }
        }

        for(int i=0; i<3; i++) {
            if(enemyScore[i] <= 0) {
                printf("You have defeated Enemy %d!\n", i+1);
                enemyX[i] = rand() % 10 + 1;
                enemyY[i] = rand() % 10 + 1;
                enemySpeed[i] = rand() % 5 + 1;
                enemyScore[i] = rand() % 10 + 1;
            }
        }

        if(playerScore >= 50) {
            gameOver = 1;
        }

        if(gameOver) {
            printf("Game Over! Your final score is %d\n", playerScore);
        }
    }

    return 0;
}