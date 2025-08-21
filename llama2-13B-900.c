//LLAMA2-13B DATASET v1.0 Category: Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define MAX_COLORS 16

typedef struct {
    char name[20];
    int x;
    int y;
    int color;
} creature_t;

creature_t creatures[10];

void init_creatures(void) {
    int i;

    for (i = 0; i < 10; i++) {
        creatures[i].x = (rand() % (MAX_WIDTH - 1)) + 1;
        creatures[i].y = (rand() % (MAX_HEIGHT - 1)) + 1;
        creatures[i].color = (rand() % MAX_COLORS) + 1;
    }
}

void update_creatures(void) {
    int i;

    for (i = 0; i < 10; i++) {
        if (creatures[i].x < 0 || creatures[i].x >= MAX_WIDTH ||
                creatures[i].y < 0 || creatures[i].y >= MAX_HEIGHT) {
            creatures[i].x = (rand() % (MAX_WIDTH - 1)) + 1;
            creatures[i].y = (rand() % (MAX_HEIGHT - 1)) + 1;
        }
        creatures[i].x += (rand() % 2) - 1;
        creatures[i].y += (rand() % 2) - 1;
    }
}

void draw_creatures(void) {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d", creatures[i].color);
        printf(" %d", creatures[i].x);
        printf(" %d", creatures[i].y);
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_creatures();

    while (1) {
        update_creatures();
        draw_creatures();
        printf("\n");
    }

    return 0;
}