//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    int dx, dy;
} Enemy;

typedef struct {
    int x, y;
    int dx, dy;
} Player;

Enemy enemies[10];
Player player;

void init() {
    int i;

    for (i = 0; i < 10; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % (HEIGHT / 2);
        enemies[i].dx = rand() % 2 ? 1 : -1;
        enemies[i].dy = rand() % 2 ? 1 : -1;
    }

    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.dx = 0;
    player.dy = 0;
}

void update() {
    int i;

    for (i = 0; i < 10; i++) {
        enemies[i].x += enemies[i].dx;
        enemies[i].y += enemies[i].dy;

        if (enemies[i].x < 0 || enemies[i].x >= WIDTH) {
            enemies[i].dx *= -1;
        }

        if (enemies[i].y < 0 || enemies[i].y >= HEIGHT) {
            enemies[i].dy *= -1;
        }
    }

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

void draw() {
    int i;

    for (i = 0; i < 10; i++) {
        printf("E");
    }

    printf("\n");

    for (i = 0; i < WIDTH; i++) {
        printf("#");
    }

    printf("\n");

    printf("P");

    for (i = 0; i < WIDTH - 1; i++) {
        printf(" ");
    }

    printf("\n");
}

int main() {
    init();

    while (1) {
        update();
        draw();
    }

    return 0;
}