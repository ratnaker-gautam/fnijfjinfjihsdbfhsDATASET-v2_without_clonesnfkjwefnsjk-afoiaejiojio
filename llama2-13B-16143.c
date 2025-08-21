//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x, y;
    int speedX, speedY;
} PEACEFUL_CREATURE;

PEACEFUL_CREATURE creatures[10];

void initCreatures(void) {
    int i;
    for (i = 0; i < 10; i++) {
        creatures[i].x = rand() % WINDOW_WIDTH;
        creatures[i].y = rand() % WINDOW_HEIGHT;
        creatures[i].speedX = (rand() % 2) - 1;
        creatures[i].speedY = (rand() % 2) - 1;
    }
}

void updateCreatures(void) {
    int i;
    for (i = 0; i < 10; i++) {
        creatures[i].x += creatures[i].speedX;
        creatures[i].y += creatures[i].speedY;
        if (creatures[i].x < 0 || creatures[i].x >= WINDOW_WIDTH ||
                creatures[i].y < 0 || creatures[i].y >= WINDOW_HEIGHT) {
            creatures[i].speedX = -creatures[i].speedX;
        }
    }
}

void drawCreatures(void) {
    int i;
    for (i = 0; i < 10; i++) {
        printf(".");
        if (creatures[i].x % 2 == 0) {
            printf(" ");
        }
    }
}

int main(void) {
    initCreatures();
    while (1) {
        updateCreatures();
        drawCreatures();
        printf("\n");
    }
    return 0;
}