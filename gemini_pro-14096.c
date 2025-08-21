//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

char map[MAP_HEIGHT][MAP_WIDTH];

int player_x, player_y;

void generate_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (rand() % 100 < 20) {
                map[y][x] = '#';
            } else {
                map[y][x] = '.';
            }
        }
    }

    map[player_y][player_x] = '@';
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player_y + dy][player_x + dx] != '#') {
        map[player_y][player_x] = '.';
        player_x += dx;
        player_y += dy;
        map[player_y][player_x] = '@';
    }
}

int main() {
    srand(time(NULL));

    player_x = MAP_WIDTH / 2;
    player_y = MAP_HEIGHT / 2;

    generate_map();

    while (1) {
        print_map();

        char input;
        scanf(" %c", &input);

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
                return 0;
        }
    }

    return 0;
}