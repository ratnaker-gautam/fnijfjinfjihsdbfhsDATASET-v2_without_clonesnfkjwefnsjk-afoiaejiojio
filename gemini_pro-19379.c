//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

typedef struct {
    int x, y;
    char ch;
} Entity;

char map[MAP_HEIGHT][MAP_WIDTH];
Entity player;

void init_map() {
    memset(map, '.', sizeof(map));
    for (int i = 0; i < MAP_HEIGHT; i++) {
        map[i][0] = '#';
        map[i][MAP_WIDTH - 1] = '#';
    }
    for (int j = 1; j < MAP_WIDTH - 1; j++) {
        map[0][j] = '#';
        map[MAP_HEIGHT - 1][j] = '#';
    }
}

void generate_level() {
    for (int i = 1; i < MAP_HEIGHT - 1; i++) {
        for (int j = 1; j < MAP_WIDTH - 1; j++) {
            if (rand() % 100 < 20) {
                map[i][j] = '#';
            }
        }
    }
}

void place_player() {
    player.x = 1 + rand() % (MAP_WIDTH - 2);
    player.y = 1 + rand() % (MAP_HEIGHT - 2);
    map[player.y][player.x] = '@';
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_map();
    generate_level();
    place_player();
    print_map();
    return 0;
}