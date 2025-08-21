//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define ENEMY_COUNT 50

typedef struct {
    int x, y;
    int dx, dy;
} Enemy;

typedef struct {
    int x, y;
    int dx, dy;
    int cooldown;
} Player;

Enemy enemies[ENEMY_COUNT];
Player player;

void init() {
    srand(time(NULL));

    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % (HEIGHT / 2);
        enemies[i].dx = (rand() % 3) - 1;
        enemies[i].dy = (rand() % 3) - 1;
    }

    player.x = WIDTH / 2;
    player.y = HEIGHT - 2;
    player.dx = 0;
    player.dy = 0;
    player.cooldown = 0;
}

void update() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].x += enemies[i].dx;
        enemies[i].y += enemies[i].dy;

        if (enemies[i].x < 0 || enemies[i].x >= WIDTH) {
            enemies[i].dx *= -1;
        }

        if (enemies[i].y < 0 || enemies[i].y >= HEIGHT / 2) {
            enemies[i].dy *= -1;
        }
    }

    player.x += player.dx;
    player.y += player.dy;

    if (player.x < 0) {
        player.x = 0;
    } else if (player.x >= WIDTH) {
        player.x = WIDTH - 1;
    }

    if (player.y < 0) {
        player.y = 0;
    } else if (player.y >= HEIGHT - 1) {
        player.y = HEIGHT - 1;
    }

    if (player.cooldown > 0) {
        player.cooldown--;
    }
}

void draw() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        printf("X");
    }

    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("O");
            } else {
                printf(".");
            }
        }

        printf("\n");
    }
}

int main() {
    init();

    while (1) {
        update();
        draw();
    }

    return 0;
}