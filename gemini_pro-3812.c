//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH  80
#define SCREEN_HEIGHT 25
#define PLAYER_WIDTH  5
#define PLAYER_HEIGHT 2
#define ENEMY_WIDTH   5
#define ENEMY_HEIGHT  2
#define ENEMY_COUNT   10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int width, height;
} Object;

Object player;
Object enemies[ENEMY_COUNT];

void init_player() {
    player.position.x = SCREEN_WIDTH / 2 - PLAYER_WIDTH / 2;
    player.position.y = SCREEN_HEIGHT - PLAYER_HEIGHT - 1;
    player.width = PLAYER_WIDTH;
    player.height = PLAYER_HEIGHT;
}

void init_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].position.x = rand() % (SCREEN_WIDTH - ENEMY_WIDTH);
        enemies[i].position.y = rand() % (SCREEN_HEIGHT - ENEMY_HEIGHT - 1);
        enemies[i].width = ENEMY_WIDTH;
        enemies[i].height = ENEMY_HEIGHT;
    }
}

void draw_screen() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            if (x >= player.position.x && x < player.position.x + player.width &&
                y >= player.position.y && y < player.position.y + player.height) {
                printf("■");
            } else {
                int enemy_found = 0;
                for (int i = 0; i < ENEMY_COUNT; i++) {
                    if (x >= enemies[i].position.x && x < enemies[i].position.x + enemies[i].width &&
                        y >= enemies[i].position.y && y < enemies[i].position.y + enemies[i].height) {
                        printf("■");
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void update_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].position.y++;
        if (enemies[i].position.y >= SCREEN_HEIGHT) {
            enemies[i].position.y = 0;
            enemies[i].position.x = rand() % (SCREEN_WIDTH - ENEMY_WIDTH);
        }
    }
}

int main() {
    srand(time(NULL));
    init_player();
    init_enemies();

    while (1) {
        draw_screen();
        update_enemies();
    }

    return 0;
}