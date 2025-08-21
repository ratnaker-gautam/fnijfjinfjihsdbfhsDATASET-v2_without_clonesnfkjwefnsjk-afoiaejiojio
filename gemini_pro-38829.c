//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
    int dx, dy;
} Enemy;

typedef struct {
    int x, y;
    int ammo;
} Player;

void init_game(Enemy enemies[], Player *player) {
    for (int i = 0; i < 10; i++) {
        enemies[i].x = i * 40 + 20;
        enemies[i].y = 100;
        enemies[i].dx = 1;
        enemies[i].dy = 0;
    }

    player->x = 200;
    player->y = 450;
    player->ammo = 10;
}

void draw_game(Enemy enemies[], Player *player) {
    for (int i = 0; i < 10; i++) {
        printf("E ");
    }

    printf("\n");

    for (int y = 0; y < 5; y++) {
        printf(" ");
        for (int x = 0; x < 10; x++) {
            Enemy *enemy = &enemies[x];
            if (enemy->y == y) {
                printf("E ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    printf("P ");
    for (int i = 0; i < player->ammo; i++) {
        printf("| ");
    }
    printf("\n\n");
}

void update_game(Enemy enemies[], Player *player) {
    for (int i = 0; i < 10; i++) {
        Enemy *enemy = &enemies[i];
        enemy->x += enemy->dx;
        enemy->y += enemy->dy;

        if (enemy->x > 400 || enemy->x < 0) {
            enemy->dx *= -1;
        }
    }

    if (player->ammo > 0) {
        player->ammo--;
    }
}

int main() {
    srand(time(NULL));
    Enemy enemies[10];
    Player player;
    init_game(enemies, &player);
    draw_game(enemies, &player);
    update_game(enemies, &player);
    return 0;
}