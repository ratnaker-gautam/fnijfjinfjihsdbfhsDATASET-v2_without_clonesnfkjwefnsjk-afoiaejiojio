//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int fuel;
    int health;
} ship;

typedef struct {
    point pos;
    int size;
    int type;
} planet;

#define MAX_PLANETS 100
#define MAX_FUEL 100
#define MAX_HEALTH 100

ship player;
planet planets[MAX_PLANETS];

void generate_universe() {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        planets[i].pos.x = rand() % 1000;
        planets[i].pos.y = rand() % 1000;
        planets[i].size = rand() % 100;
        planets[i].type = rand() % 10;
    }
}

void init_player() {
    player.pos.x = 500;
    player.pos.y = 500;
    player.fuel = MAX_FUEL;
    player.health = MAX_HEALTH;
}

void move_player(int dx, int dy) {
    player.pos.x += dx;
    player.pos.y += dy;
    player.fuel--;
}

void draw_universe() {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        printf("%d %d %d %d\n", planets[i].pos.x, planets[i].pos.y, planets[i].size, planets[i].type);
    }
}

void draw_player() {
    printf("%d %d %d %d\n", player.pos.x, player.pos.y, player.fuel, player.health);
}

int main() {
    srand(time(NULL));
    generate_universe();
    init_player();
    while (1) {
        draw_universe();
        draw_player();
        char c = getchar();
        switch (c) {
            case 'w':
                move_player(0, -1);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                return 0;
        }
    }
}