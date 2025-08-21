//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int screenWidth = 800;
    int screenHeight = 600;

    int enemyWidth = 20;
    int enemyHeight = 20;

    int playerWidth = 20;
    int playerHeight = 20;

    int enemyX = 100;
    int enemyY = 100;

    int playerX = screenWidth/2 - playerWidth/2;
    int playerY = screenHeight - playerHeight - 10;

    int enemyVelocity = 2;
    int playerVelocity = 0;

    int score = 0;

    char bullet[5];
    char enemy[5];
    char player[5];

    while (1) {
        bullet[0] = '*';
        bullet[1] = '*';
        bullet[2] = '*';
        bullet[3] = '*';
        bullet[4] = '\0';

        enemy[0] = '#';
        enemy[1] = '#';
        enemy[2] = '#';
        enemy[3] = '#';
        enemy[4] = '\0';

        player[0] = '@';
        player[1] = '@';
        player[2] = '@';
        player[3] = '@';
        player[4] = '\0';

        if (playerX > screenWidth/2) {
            playerX = screenWidth/2;
            playerVelocity = -playerVelocity;
        }
        if (playerX < screenWidth/2) {
            playerX = screenWidth/2;
            playerVelocity = playerVelocity;
        }

        if (playerY < 0) {
            playerY = 0;
            playerVelocity = -playerVelocity;
        }
        if (playerY > screenHeight - playerHeight) {
            playerY = screenHeight - playerHeight;
            playerVelocity = -playerVelocity;
        }

        if (enemyX > screenWidth - enemyWidth) {
            enemyX = 0;
            enemyVelocity = -enemyVelocity;
        }
        if (enemyX < 0) {
            enemyX = screenWidth - enemyWidth;
            enemyVelocity = enemyVelocity;
        }

        if (enemyY < 0) {
            enemyY = 0;
            enemyVelocity = -enemyVelocity;
        }
        if (enemyY > screenHeight - enemyHeight) {
            enemyY = screenHeight - enemyHeight;
            enemyVelocity = -enemyVelocity;
        }

        if (bullet[0] == '*' && bullet[1] == '*' && bullet[2] == '*' && bullet[3] == '*') {
            bullet[0] = '*';
            bullet[1] = '*';
            bullet[2] = '*';
            bullet[3] = '*';
            bullet[4] = '\0';
            score++;
        }

        printf("Score: %d\n", score);

        if (playerX < enemyX + enemyWidth && playerX > enemyX && playerY < enemyY + enemyHeight && playerY > enemyY) {
            playerVelocity = -playerVelocity;
        }

        if (enemyX < playerX + playerWidth && enemyX > playerX && enemyY < playerY + playerHeight && enemyY > playerY) {
            printf("Game Over!\n");
            break;
        }

        if (enemyX < playerX && enemyX > playerX - enemyWidth && enemyY < playerY && enemyY > playerY - playerHeight) {
            playerVelocity = -playerVelocity;
        }

        if (playerY < enemyY && playerY > enemyY - playerHeight && playerX < enemyX && playerX > enemyX - enemyWidth) {
            printf("Game Over!\n");
            break;
        }

        if (playerVelocity > 0) {
            playerX += playerVelocity;
        } else {
            playerX -= playerVelocity;
        }

        if (playerVelocity < 0) {
            playerY += playerVelocity;
        } else {
            playerY -= playerVelocity;
        }

        if (playerVelocity == 0) {
            playerVelocity = 0;
        } else {
            playerVelocity = -playerVelocity;
        }

        if (enemyVelocity > 0) {
            enemyX += enemyVelocity;
        } else {
            enemyX -= enemyVelocity;
        }

        if (enemyVelocity < 0) {
            enemyY += enemyVelocity;
        } else {
            enemyY -= enemyVelocity;
        }

        if (enemyVelocity == 0) {
            enemyVelocity = 0;
        } else {
            enemyVelocity = -enemyVelocity;
        }

        system("clear");

        printf("%s %s %s\n", bullet, player, enemy);

        fflush(stdout);
    }

    return 0;
}