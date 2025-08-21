//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 80

#define ROW_BOUND 20

#define BULLET_SPEED 5
#define SHIP_SPEED 3

#define NUM_BULLETS 5
#define NUM_SHIPS 3

#define GAME_SPEED 100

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
        ships[i].x = RIGHT_BOUND / 2;
        ships[i].y = ROW_BOUND - 1;
        ships[i].direction = 1;
    }
}

void initializeBullets() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].x = LEFT_BOUND - 1;
        bullets[i].y = ROW_BOUND - 1;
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

        if (ships[i].x > RIGHT_BOUND) {
            ships[i].direction = 2;
        } else if (ships[i].x < LEFT_BOUND) {
            ships[i].direction = 1;
        }

        if (ships[i].y < 0) {
            ships[i].direction = 4;
        } else if (ships[i].y > ROW_BOUND - 1) {
            ships[i].direction = 3;
        }
    }
}

void moveBullets() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].x += bullets[i].direction * BULLET_SPEED;

        if (bullets[i].x > RIGHT_BOUND || bullets[i].x < LEFT_BOUND) {
            bullets[i].direction *= -1;
        }

        if (bullets[i].y < 0) {
            bullets[i].direction = 1;
        }
    }
}

void checkCollisions() {
    for (int i = 0; i < NUM_SHIPS; i++) {
        for (int j = 0; j < NUM_BULLETS; j++) {
            if (ships[i].x == bullets[j].x && ships[i].y == bullets[j].y) {
                ships[i].x = RIGHT_BOUND / 2;
                ships[i].y = ROW_BOUND - 1;
                bullets[j].x = LEFT_BOUND - 1;
                bullets[j].y = ROW_BOUND - 1;
            }
        }
    }
}

int main() {
    initializeShips();
    initializeBullets();

    srand(time(NULL));

    int score = 0;
    int game_over = 0;

    while (!game_over) {
        moveShips();
        moveBullets();
        checkCollisions();

        // Draw the game screen
        for (int i = 0; i < ROW_BOUND; i++) {
            for (int j = 0; j < RIGHT_BOUND; j++) {
                if (ships[0].x == j && ships[0].y == i) {
                    printf("S");
                } else if (bullets[0].x == j && bullets[0].y == i) {
                    printf("B");
                } else {
                    printf(".");
                }
            }

            printf("\n");
        }

        // Update the score and check for game over
        score++;
        if (ships[0].y == 0) {
            game_over = 1;
        }
    }

    // Game over screen
    printf("Game Over! Your score: %d", score);

    return 0;
}