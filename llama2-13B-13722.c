//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROCKET_SPEED 5
#define GRAVITY 10
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x;
    int y;
    int speedX;
    int speedY;
} Rocket;

Rocket rocketArray[10];
int score = 0;
int lives = 3;

void initRockets(void);
void updateRockets(void);
void drawRockets(void);
void checkCollisions(void);

int main(void) {
    initRockets();

    while (1) {
        updateRockets();
        drawRockets();
        checkCollisions();

        if (lives == 0) {
            printf("Game Over! Score: %d\n", score);
            break;
        }
    }

    return 0;
}

void initRockets(void) {
    int i;

    for (i = 0; i < 10; i++) {
        rocketArray[i].x = (rand() % WINDOW_WIDTH) - WINDOW_WIDTH / 2;
        rocketArray[i].y = (rand() % WINDOW_HEIGHT) - WINDOW_HEIGHT / 2;
        rocketArray[i].speedX = ROCKET_SPEED * (rand() % 2) - ROCKET_SPEED / 2;
        rocketArray[i].speedY = ROCKET_SPEED * (rand() % 2) - ROCKET_SPEED / 2;
    }
}

void updateRockets(void) {
    int i;

    for (i = 0; i < 10; i++) {
        rocketArray[i].x += rocketArray[i].speedX;
        rocketArray[i].y += rocketArray[i].speedY;

        if (rocketArray[i].x < 0) {
            rocketArray[i].speedX = -rocketArray[i].speedX;
        }

        if (rocketArray[i].y + rocketArray[i].speedY > WINDOW_HEIGHT) {
            rocketArray[i].speedY = -rocketArray[i].speedY;
        }
    }
}

void drawRockets(void) {
    int i;

    for (i = 0; i < 10; i++) {
        printf("{%d, %d}", rocketArray[i].x, rocketArray[i].y);
    }
}

void checkCollisions(void) {
    int i, j;

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (distance(rocketArray[i], rocketArray[j]) < 5) {
                // Collision detected!
                lives--;
                rocketArray[i].speedX = -rocketArray[i].speedX;
                rocketArray[j].speedX = -rocketArray[j].speedX;
            }
        }
    }
}

int distance(Rocket a, Rocket b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}