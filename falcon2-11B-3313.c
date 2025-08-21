//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    int x, y;
    int score;
} Ship;

typedef struct {
    int x, y;
} Bullet;

int main() {
    Ship playerShip;
    Ship alienShip;
    int score = 0;
    int gameOver = 0;
    Point shipOrigin = {0, 0};
    Point alienOrigin = {0, 0};
    Point bulletOrigin = {0, 0};
    int bulletSpeed = 1;
    int gameSpeed = 1;
    int frame = 0;
    int width = 800;
    int height = 600;
    int alienCount = 10;

    playerShip.x = (width / 2) - 15;
    playerShip.y = (height / 2) - 15;
    alienShip.x = alienOrigin.x + ((width / 2) - 15);
    alienShip.y = alienOrigin.y + ((height / 2) - 15);
    bulletOrigin.x = (width / 2) - 15;
    bulletOrigin.y = (height / 2) - 15;
    bulletOrigin.x += bulletSpeed;

    while (gameOver == 0) {
        frame++;
        gameOver = 0;
        printf("Score: %d\n", score);
        printf("Player Ship x: %d, y: %d\n", playerShip.x, playerShip.y);
        printf("Alien Ship x: %d, y: %d\n", alienShip.x, alienShip.y);
        printf("Bullet Origin x: %d, y: %d\n", bulletOrigin.x, bulletOrigin.y);
        printf("Bullet Speed: %d\n", bulletSpeed);
        printf("Game Speed: %d\n", gameSpeed);

        if (playerShip.x < 0 || playerShip.x > width - 30 || playerShip.y < 0 || playerShip.y > height - 30) {
            gameOver = 1;
            printf("Game Over!\n");
        }
        if (alienShip.x > width || alienShip.y > height) {
            alienOrigin.x = (rand() % (width - 30)) + 30;
            alienOrigin.y = (rand() % (height - 30)) + 30;
            alienShip.x = alienOrigin.x + ((width / 2) - 15);
            alienShip.y = alienOrigin.y + ((height / 2) - 15);
        }
        if (bulletOrigin.x < 0 || bulletOrigin.x > width || bulletOrigin.y < 0 || bulletOrigin.y > height) {
            bulletOrigin.x = (width / 2) - 15;
            bulletOrigin.y = (height / 2) - 15;
        }
        if (bulletOrigin.x < alienShip.x && bulletOrigin.x > alienShip.x - 10 && bulletOrigin.y < alienShip.y && bulletOrigin.y > alienShip.y - 10) {
            score++;
            bulletOrigin.x = (width / 2) - 15;
            bulletOrigin.y = (height / 2) - 15;
            alienShip.x = alienOrigin.x + ((width / 2) - 15);
            alienShip.y = alienOrigin.y + ((height / 2) - 15);
        }
        if (frame % gameSpeed == 0) {
            alienShip.x += 1;
        }
        if (frame % gameSpeed == 0) {
            alienOrigin.y += 1;
        }
        if (frame % gameSpeed == 0) {
            alienOrigin.x -= 1;
        }
        if (frame % gameSpeed == 0) {
            alienOrigin.y -= 1;
        }
    }

    return 0;
}