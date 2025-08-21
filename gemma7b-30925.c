//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define invader_WIDTH 5
#define invader_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

#define PLAYER_WIDTH 2
#define PLAYER_HEIGHT 2

#define MOVING_SPEED 5
#define BULLET_SPEED 10

typedef struct invader {
    int x;
    int y;
    int direction;
} invader_t;

typedef struct bullet {
    int x;
    int y;
} bullet_t;

typedef struct player {
    int x;
    int y;
} player_t;

invader_t invaders[50];
bullet_t bullets[100];
player_t player;

void initialize_invaders() {
    for (int i = 0; i < 50; i++) {
        invaders[i].x = i % SCREEN_WIDTH;
        invaders[i].y = 0;
        invaders[i].direction = 1;
    }
}

void initialize_bullets() {
    for (int i = 0; i < 100; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
    }
}

void initialize_player() {
    player.x = SCREEN_WIDTH / 2;
    player.y = SCREEN_HEIGHT - 1;
}

void draw_invaders() {
    for (int i = 0; i < 50; i++) {
        printf("o ");
    }
    printf("\n");
}

void draw_bullets() {
    for (int i = 0; i < 100; i++) {
        if (bullets[i].x != -1 && bullets[i].y != -1) {
            printf("o ");
        }
    }
    printf("\n");
}

void draw_player() {
    printf("o ");
    printf("o ");
    printf("\n");
    printf("o ");
    printf("o ");
    printf("\n");
}

void move_invaders() {
    for (int i = 0; i < 50; i++) {
        switch (invaders[i].direction) {
            case 1:
                invaders[i].x++;
                break;
            case -1:
                invaders[i].x--;
                break;
            case 2:
                invaders[i].y++;
                break;
            case -2:
                invaders[i].y--;
                break;
        }
        if (invaders[i].x >= SCREEN_WIDTH - invader_WIDTH || invaders[i].x <= 0) {
            invaders[i].direction *= -1;
        }
        if (invaders[i].y >= SCREEN_HEIGHT - invader_HEIGHT) {
            invaders[i].direction = -2;
        }
    }
}

void move_bullets() {
    for (int i = 0; i < 100; i++) {
        bullets[i].x += BULLET_SPEED;
        if (bullets[i].x >= SCREEN_WIDTH) {
            bullets[i].x = -1;
            bullets[i].y = -1;
        }
    }
}

void collision_check() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 50; j++) {
            if (bullets[i].x == invaders[j].x && bullets[i].y == invaders[j].y) {
                bullets[i].x = -1;
                bullets[i].y = -1;
                invaders[j].x = -1;
                invaders[j].y = -1;
            }
        }
    }
}

int main() {
    initialize_invaders();
    initialize_bullets();
    initialize_player();

    while (1) {
        draw_invaders();
        draw_bullets();
        draw_player();

        move_invaders();
        move_bullets();
        collision_check();

        if (invaders[0].x == -1) {
            printf("You win!\n");
            break;
        }

        if (player.x <= 0 || player.x >= SCREEN_WIDTH - PLAYER_WIDTH || player.y <= 0) {
            printf("Game over!\n");
            break;
        }

        sleep(0.1);
    }

    return 0;
}