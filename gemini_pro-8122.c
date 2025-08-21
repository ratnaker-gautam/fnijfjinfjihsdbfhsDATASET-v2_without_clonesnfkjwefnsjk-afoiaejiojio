//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
} pos;

typedef struct {
    char c;
    bool solid;
} tile;

typedef struct {
    pos pos;
    int health;
} entity;

tile map[HEIGHT][WIDTH];
entity player;
entity enemies[10];
int num_enemies = 0;

void init_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 100 < 50) {
                map[y][x].c = '#';
                map[y][x].solid = true;
            } else {
                map[y][x].c = '.';
                map[y][x].solid = false;
            }
        }
    }
}

void init_player() {
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT / 2;
    player.health = 100;
}

void init_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        enemies[i].pos.x = rand() % WIDTH;
        enemies[i].pos.y = rand() % HEIGHT;
        enemies[i].health = 100;
    }
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player.pos.x == x && player.pos.y == y) {
                printf("@");
            } else {
                printf("%c", map[y][x].c);
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    pos new_pos = {player.pos.x + dx, player.pos.y + dy};
    if (new_pos.x >= 0 && new_pos.x < WIDTH && new_pos.y >= 0 && new_pos.y < HEIGHT && !map[new_pos.y][new_pos.x].solid) {
        player.pos = new_pos;
    }
}

void move_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        int dx = player.pos.x - enemies[i].pos.x;
        int dy = player.pos.y - enemies[i].pos.y;
        if (abs(dx) + abs(dy) > 1) {
            dx /= abs(dx);
            dy /= abs(dy);
        }
        pos new_pos = {enemies[i].pos.x + dx, enemies[i].pos.y + dy};
        if (new_pos.x >= 0 && new_pos.x < WIDTH && new_pos.y >= 0 && new_pos.y < HEIGHT && !map[new_pos.y][new_pos.x].solid) {
            enemies[i].pos = new_pos;
        }
    }
}

void attack_player(entity *attacker) {
    player.health -= 10;
    if (player.health <= 0) {
        printf("You died!\n");
        exit(0);
    }
}

void attack_enemy(int index) {
    enemies[index].health -= 10;
    if (enemies[index].health <= 0) {
        enemies[index] = enemies[num_enemies - 1];
        num_enemies--;
    }
}

int main() {
    srand(time(NULL));

    init_map();
    init_player();
    init_enemies();

    while (true) {
        draw_map();

        char input = getchar();
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                exit(0);
                break;
        }

        move_enemies();

        for (int i = 0; i < num_enemies; i++) {
            if (enemies[i].pos.x == player.pos.x && enemies[i].pos.y == player.pos.y) {
                attack_player(&enemies[i]);
            }
        }

        for (int i = 0; i < num_enemies; i++) {
            if (player.pos.x == enemies[i].pos.x && player.pos.y == enemies[i].pos.y) {
                attack_enemy(i);
            }
        }
    }

    return 0;
}