//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

#define PLAYER_CHAR '@'
#define ENEMY_CHAR 'E'
#define WALL_CHAR '#'
#define GOAL_CHAR 'G'

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int hp;
    int attack;
} Entity;

Entity player;
Entity enemy[10];
int map[MAP_HEIGHT][MAP_WIDTH];

void init_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = WALL_CHAR;
            } else {
                map[i][j] = ' ';
            }
        }
    }
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void init_player() {
    player.pos.x = 10;
    player.pos.y = 10;
    player.hp = 100;
    player.attack = 10;
}

void init_enemy() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        enemy[i].pos.x = rand() % (MAP_WIDTH - 2) + 1;
        enemy[i].pos.y = rand() % (MAP_HEIGHT - 2) + 1;
        enemy[i].hp = 100;
        enemy[i].attack = 10;
    }
}

void move_player(int dx, int dy) {
    if (map[player.pos.y + dy][player.pos.x + dx] != WALL_CHAR) {
        player.pos.x += dx;
        player.pos.y += dy;
    }
}

void move_enemy() {
    for (int i = 0; i < 10; i++) {
        int dx = player.pos.x - enemy[i].pos.x;
        int dy = player.pos.y - enemy[i].pos.y;
        if (abs(dx) + abs(dy) <= 1) {
            if (player.hp > 0) {
                player.hp -= enemy[i].attack;
            }
        } else {
            if (dx > 0) {
                enemy[i].pos.x++;
            } else if (dx < 0) {
                enemy[i].pos.x--;
            }
            if (dy > 0) {
                enemy[i].pos.y++;
            } else if (dy < 0) {
                enemy[i].pos.y--;
            }
        }
    }
}

void draw_entities() {
    map[player.pos.y][player.pos.x] = PLAYER_CHAR;
    for (int i = 0; i < 10; i++) {
        map[enemy[i].pos.y][enemy[i].pos.x] = ENEMY_CHAR;
    }
}

int main() {
    init_map();
    init_player();
    init_enemy();

    while (player.hp > 0) {
        print_map();
        draw_entities();

        int dx, dy;
        scanf("%d %d", &dx, &dy);
        move_player(dx, dy);
        move_enemy();
    }

    printf("Game Over!\n");
    return 0;
}