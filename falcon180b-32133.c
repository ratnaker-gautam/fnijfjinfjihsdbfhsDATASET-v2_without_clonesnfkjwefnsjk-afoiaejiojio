//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define KNIGHT_ASCII '@'
#define DRAGON_ASCII 'D'
#define TREASURE_ASCII '$'
#define CASTLE_ASCII 'C'
#define EMPTY_ASCII '.'

enum {
    MAP_WIDTH = 20,
    MAP_HEIGHT = 10,
    NUM_KNIGHTS = 5,
    NUM_DRAGONS = 3,
    NUM_TREASURES = 2,
    NUM_CASTLES = 1
};

void generate_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = EMPTY_ASCII;
        }
    }

    srand(time(NULL));

    for (int i = 0; i < NUM_CASTLES; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x]!= EMPTY_ASCII);

        map[y][x] = CASTLE_ASCII;
    }

    for (int i = 0; i < NUM_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x]!= EMPTY_ASCII);

        map[y][x] = TREASURE_ASCII;
    }

    for (int i = 0; i < NUM_DRAGONS; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x]!= EMPTY_ASCII);

        map[y][x] = DRAGON_ASCII;
    }

    for (int i = 0; i < NUM_KNIGHTS; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x]!= EMPTY_ASCII);

        map[y][x] = KNIGHT_ASCII;
    }
}

void print_map(const char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    char map[MAP_HEIGHT][MAP_WIDTH];

    generate_map(map);
    print_map(map);

    return 0;
}