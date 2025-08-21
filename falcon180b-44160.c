//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

#define WALL '#'
#define EMPTY''
#define ROAD '.'

void init_map(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = WALL;
        }
    }
}

void print_map(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void generate_road(int x, int y, int len, char map[ROWS][COLS]) {
    int dir = rand() % 4; // 0: up, 1: right, 2: down, 3: left
    switch (dir) {
        case 0:
            for (int i = 0; i < len; i++) {
                map[x][y + i] = ROAD;
            }
            break;
        case 1:
            for (int i = 0; i < len; i++) {
                map[x + i][y] = ROAD;
            }
            break;
        case 2:
            for (int i = 0; i < len; i++) {
                map[x + i][y + len - 1] = ROAD;
            }
            break;
        case 3:
            for (int i = 0; i < len; i++) {
                map[x + len - 1][y + i] = ROAD;
            }
            break;
    }
}

int main() {
    srand(time(NULL));

    char map[ROWS][COLS] = {{0}};
    init_map(map);

    int num_roads = rand() % 10 + 1;
    for (int i = 0; i < num_roads; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        int len = rand() % 6 + 3;
        generate_road(x, y, len, map);
    }

    print_map(map);

    return 0;
}