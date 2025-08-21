//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 100
#define MAP_HEIGHT 100

char map[MAP_WIDTH][MAP_HEIGHT];

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    char symbol;
} Entity;

Entity player;
Entity enemies[10];

void generate_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[x][y] = '.';
        }
    }

    for (int i = 0; i < 100; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        map[x][y] = '#';
    }
}

void place_player() {
    player.position.x = MAP_WIDTH / 2;
    player.position.y = MAP_HEIGHT / 2;
    map[player.position.x][player.position.y] = '@';
}

void place_enemies() {
    for (int i = 0; i < 10; i++) {
        enemies[i].position.x = rand() % MAP_WIDTH;
        enemies[i].position.y = rand() % MAP_HEIGHT;
        enemies[i].symbol = 'E';
        map[enemies[i].position.x][enemies[i].position.y] = enemies[i].symbol;
    }
}

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[x][y]);
        }
        printf("\n");
    }
}

void update_player(int dx, int dy) {
    map[player.position.x][player.position.y] = '.';
    player.position.x += dx;
    player.position.y += dy;
    map[player.position.x][player.position.y] = '@';
}

void update_enemies() {
    for (int i = 0; i < 10; i++) {
        int dx = player.position.x - enemies[i].position.x;
        int dy = player.position.y - enemies[i].position.y;
        if (dx > 0) {
            dx = 1;
        } else if (dx < 0) {
            dx = -1;
        }
        if (dy > 0) {
            dy = 1;
        } else if (dy < 0) {
            dy = -1;
        }
        map[enemies[i].position.x][enemies[i].position.y] = '.';
        enemies[i].position.x += dx;
        enemies[i].position.y += dy;
        map[enemies[i].position.x][enemies[i].position.y] = 'E';
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    place_player();
    place_enemies();

    while (1) {
        draw_map();

        int key = getchar();
        switch (key) {
            case 'w':
                update_player(0, -1);
                break;
            case 's':
                update_player(0, 1);
                break;
            case 'a':
                update_player(-1, 0);
                break;
            case 'd':
                update_player(1, 0);
                break;
            case 'q':
                return 0;
        }

        update_enemies();
    }

    return 0;
}