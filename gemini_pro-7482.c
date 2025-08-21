//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 20

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int hp;
} Invader;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Player;

Invader invaders[100];
Player player;

void init_game() {
    for (int i = 0; i < 100; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = rand() % HEIGHT;
        invaders[i].dx = 1;
        invaders[i].dy = 1;
        invaders[i].hp = 1;
    }

    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.dx = 0;
    player.dy = 0;
}

void update_game() {
    for (int i = 0; i < 100; i++) {
        invaders[i].x += invaders[i].dx;
        invaders[i].y += invaders[i].dy;

        if (invaders[i].x < 0 || invaders[i].x >= WIDTH) {
            invaders[i].dx *= -1;
        }

        if (invaders[i].y < 0 || invaders[i].y >= HEIGHT) {
            invaders[i].dy *= -1;
        }

        if (invaders[i].hp <= 0) {
            invaders[i].x = rand() % WIDTH;
            invaders[i].y = rand() % HEIGHT;
            invaders[i].hp = 1;
        }
    }

    player.x += player.dx;

    if (player.x < 0) {
        player.x = 0;
    } else if (player.x >= WIDTH) {
        player.x = WIDTH - 1;
    }
}

void draw_game() {
    for (int i = 0; i < 100; i++) {
        printf("X");
    }

    printf("\n");

    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            if (i == player.x && j == player.y) {
                printf("P");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_game();

    while (1) {
        update_game();
        draw_game();
    }

    return 0;
}