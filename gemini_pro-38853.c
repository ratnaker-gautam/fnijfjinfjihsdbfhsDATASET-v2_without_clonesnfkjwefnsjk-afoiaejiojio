//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_INVADERS 64

typedef struct {
    int x, y;
    int dx, dy;
} Invader;

typedef struct {
    int x, y;
    int dx, dy;
} Player;

Invader invaders[MAX_INVADERS];
Player player;
char screen[HEIGHT][WIDTH];

void draw_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].x >= 0 && invaders[i].x < WIDTH && invaders[i].y >= 0 && invaders[i].y < HEIGHT) {
            screen[invaders[i].y][invaders[i].x] = 'X';
        }
    }

    if (player.x >= 0 && player.x < WIDTH && player.y >= 0 && player.y < HEIGHT) {
        screen[player.y][player.x] = 'P';
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", screen[y][x]);
        }
        printf("\n");
    }
}

void update_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x += invaders[i].dx;
        invaders[i].y += invaders[i].dy;

        if (invaders[i].x < 0 || invaders[i].x >= WIDTH) {
            invaders[i].dx = -invaders[i].dx;
        }
        if (invaders[i].y < 0 || invaders[i].y >= HEIGHT) {
            invaders[i].dy = -invaders[i].dy;
        }
    }
}

void update_player() {
    player.x += player.dx;
    player.y += player.dy;

    if (player.x < 0) {
        player.x = 0;
    }
    if (player.x >= WIDTH) {
        player.x = WIDTH - 1;
    }
    if (player.y < 0) {
        player.y = 0;
    }
    if (player.y >= HEIGHT) {
        player.y = HEIGHT - 1;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = rand() % HEIGHT;
        invaders[i].dx = (rand() % 2) * 2 - 1;
        invaders[i].dy = (rand() % 2) * 2 - 1;
    }

    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.dx = 0;
    player.dy = 0;

    while (1) {
        draw_screen();
        update_invaders();
        update_player();
    }

    return 0;
}