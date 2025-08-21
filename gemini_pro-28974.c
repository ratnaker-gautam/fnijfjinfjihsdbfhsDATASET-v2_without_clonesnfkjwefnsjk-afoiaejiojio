//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define SHIP_X 40
#define SHIP_Y 12

#define ENEMY_COUNT 5

struct enemy {
    int x;
    int y;
    int speed;
};

struct player {
    int x;
    int y;
    int speed;
};

void init_player(struct player *player) {
    player->x = SHIP_X;
    player->y = SHIP_Y;
    player->speed = 1;
}

void init_enemies(struct enemy *enemies, int count) {
    for (int i = 0; i < count; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        enemies[i].speed = rand() % 3 + 1;
    }
}

void draw_player(struct player *player) {
    printf("^");
}

void draw_enemies(struct enemy *enemies, int count) {
    for (int i = 0; i < count; i++) {
        printf("@");
    }
}

void move_player(struct player *player) {
    char input = getchar();
    switch (input) {
        case 'w':
            player->y--;
            break;
        case 's':
            player->y++;
            break;
        case 'a':
            player->x--;
            break;
        case 'd':
            player->x++;
            break;
    }
}

void move_enemies(struct enemy *enemies, int count) {
    for (int i = 0; i < count; i++) {
        enemies[i].x += enemies[i].speed;
        enemies[i].y += enemies[i].speed;

        if (enemies[i].x < 0) {
            enemies[i].x = WIDTH - 1;
        } else if (enemies[i].x > WIDTH - 1) {
            enemies[i].x = 0;
        }

        if (enemies[i].y < 0) {
            enemies[i].y = HEIGHT - 1;
        } else if (enemies[i].y > HEIGHT - 1) {
            enemies[i].y = 0;
        }
    }
}

int check_collisions(struct player *player, struct enemy *enemies, int count) {
    for (int i = 0; i < count; i++) {
        if (player->x == enemies[i].x && player->y == enemies[i].y) {
            return 1;
        }
    }

    return 0;
}

void game_loop() {
    struct player player;
    struct enemy enemies[ENEMY_COUNT];

    init_player(&player);
    init_enemies(enemies, ENEMY_COUNT);

    while (1) {
        system("clear");

        draw_player(&player);
        draw_enemies(enemies, ENEMY_COUNT);

        move_player(&player);
        move_enemies(enemies, ENEMY_COUNT);

        if (check_collisions(&player, enemies, ENEMY_COUNT)) {
            printf("Game over!\n");
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    game_loop();

    return 0;
}