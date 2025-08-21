//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_INVADERS 100

typedef struct {
    int x, y;
    int vx, vy;
    int alive;
} Invader;

Invader invaders[NUM_INVADERS];
char screen[HEIGHT][WIDTH];

void init_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
}

void draw_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
}

void init_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = rand() % HEIGHT;
        invaders[i].vx = 1 + rand() % 3;
        invaders[i].vy = 1 + rand() % 3;
        invaders[i].alive = 1;
    }
}

void move_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (!invaders[i].alive) {
            continue;
        }
        invaders[i].x += invaders[i].vx;
        invaders[i].y += invaders[i].vy;
        if (invaders[i].x < 0 || invaders[i].x >= WIDTH) {
            invaders[i].vx = -invaders[i].vx;
        }
        if (invaders[i].y < 0 || invaders[i].y >= HEIGHT) {
            invaders[i].vy = -invaders[i].vy;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (!invaders[i].alive) {
            continue;
        }
        screen[invaders[i].y][invaders[i].x] = 'X';
    }
}

int main() {
    srand(time(NULL));
    init_screen();
    init_invaders();
    while (1) {
        move_invaders();
        draw_invaders();
        draw_screen();
    }
    return 0;
}