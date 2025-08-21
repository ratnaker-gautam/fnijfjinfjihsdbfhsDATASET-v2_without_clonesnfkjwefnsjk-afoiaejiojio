//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define invader_WIDTH 3
#define invader_HEIGHT 5

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

typedef struct invader {
    int x;
    int y;
    int dx;
    int dy;
} invader_t;

typedef struct bullet {
    int x;
    int y;
    int dx;
    int dy;
} bullet_t;

invader_t invaders[MAX_WIDTH * MAX_HEIGHT];
bullet_t bullets[MAX_WIDTH * MAX_HEIGHT];

void initialize_invaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        invaders[i].x = -1;
        invaders[i].y = -1;
        invaders[i].dx = 1;
        invaders[i].dy = 0;
    }
}

void initialize_bullets() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].dx = 0;
        bullets[i].dy = 0;
    }
}

void draw_invaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (invaders[i].x != -1 && invaders[i].y != -1) {
            printf("%c", '#');
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void draw_bullets() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (bullets[i].x != -1 && bullets[i].y != -1) {
            printf("%c", '*');
        }
    }
    printf("\n");
}

void move_invaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        invaders[i].x += invaders[i].dx;
        invaders[i].y += invaders[i].dy;

        if (invaders[i].x >= MAX_WIDTH - invader_WIDTH || invaders[i].x <= 0) {
            invaders[i].dx *= -1;
        }

        if (invaders[i].y >= MAX_HEIGHT - invader_HEIGHT) {
            invaders[i].dy *= -1;
        }
    }
}

void move_bullets() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        bullets[i].x += bullets[i].dx;
        bullets[i].y += bullets[i].dy;

        if (bullets[i].x >= MAX_WIDTH - BULLET_WIDTH || bullets[i].x <= 0) {
            bullets[i].dx *= -1;
        }

        if (bullets[i].y >= MAX_HEIGHT - BULLET_HEIGHT) {
            bullets[i].dx = 0;
            bullets[i].dy = -1;
        }
    }
}

int main() {
    initialize_invaders();
    initialize_bullets();

    while (1) {
        draw_invaders();
        draw_bullets();
        move_invaders();
        move_bullets();

        if (invaders[0].y >= MAX_HEIGHT - invader_HEIGHT) {
            printf("GAME OVER!\n");
            break;
        }

        sleep(1);
    }

    return 0;
}