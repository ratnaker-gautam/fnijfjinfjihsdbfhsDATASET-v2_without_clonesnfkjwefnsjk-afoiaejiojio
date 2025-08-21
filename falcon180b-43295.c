//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_SIZE WIDTH * HEIGHT
#define NUM_MONSTERS 10
#define PLAYER_SPEED 2
#define MONSTER_SPEED 1

enum {
    WALL = '#',
    FLOOR = '.',
    PLAYER = '@',
    MONSTER = 'M'
};

void generate_map(char map[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            map[y][x] = rand() % 2? WALL : FLOOR;
        }
    }
}

void print_map(const char map[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void move_player(char map[HEIGHT][WIDTH], int *x, int *y, int dx, int dy) {
    int nx, ny;
    nx = *x + dx;
    ny = *y + dy;
    if (map[ny][nx] == FLOOR) {
        *x = nx;
        *y = ny;
    }
}

void move_monsters(char map[HEIGHT][WIDTH], int num_monsters, int player_x, int player_y) {
    int i, mx, my;
    for (i = 0; i < num_monsters; i++) {
        mx = rand() % WIDTH;
        my = rand() % HEIGHT;
        while (map[my][mx]!= FLOOR) {
            mx = rand() % WIDTH;
            my = rand() % HEIGHT;
        }
        map[my][mx] = MONSTER;
    }
}

int main() {
    srand(time(NULL));
    char map[HEIGHT][WIDTH];
    generate_map(map);
    int player_x = 0, player_y = 0;
    map[player_y][player_x] = PLAYER;
    int num_monsters = rand() % (NUM_MONSTERS + 1);
    move_monsters(map, num_monsters, player_x, player_y);
    print_map(map);
    return 0;
}