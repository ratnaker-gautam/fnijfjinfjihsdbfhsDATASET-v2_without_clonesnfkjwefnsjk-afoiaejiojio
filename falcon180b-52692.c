//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 25
#define COLS 80
#define MAP_SIZE (ROWS*COLS)

enum {
    WALL = '#',
    FLOOR = '.',
    PLAYER = '@',
    ENEMY = '%',
    EXIT = 'E'
};

void generate_map(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            map[i][j] = WALL;
        }
    }

    int start_x = rand() % COLS;
    int start_y = rand() % ROWS;
    map[start_y][start_x] = FLOOR;

    int end_x = rand() % COLS;
    int end_y = rand() % ROWS;
    map[end_y][end_x] = EXIT;
}

void print_map(const char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char map[ROWS][COLS];
    generate_map(map);

    print_map(map);

    return 0;
}