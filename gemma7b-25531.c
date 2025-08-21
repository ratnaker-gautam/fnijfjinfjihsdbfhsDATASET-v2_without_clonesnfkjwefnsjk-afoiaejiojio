//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define LEFT_BOUND 0
#define RIGHT_BOUND WIDTH - 1

#define BULLET_SPEED 5
#define SHIP_SPEED 3

#define NUM_BULLETS 5
#define NUM_SHIPS 3

typedef struct Ship {
    int x;
    int y;
    int direction;
} Ship;

typedef struct Bullet {
    int x;
    int y;
    int direction;
} Bullet;

Ship ships[NUM_SHIPS];
Bullet bullets[NUM_BULLETS];

void initializeShips() {
    for (int i = 0; i < NUM_SHIPS; i++) {
        ships[i].x = WIDTH / 2;
        ships[i].y = HEIGHT - 1;
        ships[i].direction = 1;
    }
}

void initializeBullets() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].direction = 0;
    }
}

void moveShips() {
    for (int i = 0; i < NUM_SHIPS; i++) {
        switch (ships[i].direction) {
            case 1:
                ships[i].x++;
                break;
            case 2:
                ships[i].x--;
                break;
            case 3:
                ships[i].y--;
                break;
            case 4:
                ships[i].y++;
                break;
        }

        if (ships[i].x < LEFT_BOUND) {
            ships[i].direction = 2;
        } else if (ships[i].x > RIGHT_BOUND) {
            ships[i].direction = 1;
        }

        if (ships[i].y < 0) {
            ships[i].direction = 4;
        } else if (ships[i].y > HEIGHT - 1) {
            ships[i].direction = 3;
        }
    }
}

void moveBullets() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].x += bullets[i].direction * BULLET_SPEED;

        if (bullets[i].x < LEFT_BOUND || bullets[i].x > RIGHT_BOUND) {
            bullets[i].direction *= -1;
        }

        if (bullets[i].y < 0) {
            bullets[i].direction = -1;
        } else if (bullets[i].y > HEIGHT - 1) {
            bullets[i].direction = 1;
        }
    }
}

void draw() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int i = 0; i < NUM_SHIPS; i++) {
                if (ships[i].x == x && ships[i].y == y) {
                    printf("S");
                }
            }

            for (int i = 0; i < NUM_BULLETS; i++) {
                if (bullets[i].x == x && bullets[i].y == y) {
                    printf("B");
                }
            }

            if (x == 0) {
                printf("==");
            } else if (x == WIDTH - 1) {
                printf("==");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main() {
    initializeShips();
    initializeBullets();

    srand(time(NULL));

    while (1) {
        moveShips();
        moveBullets();
        draw();

        if (ships[0].x == RIGHT_BOUND) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}