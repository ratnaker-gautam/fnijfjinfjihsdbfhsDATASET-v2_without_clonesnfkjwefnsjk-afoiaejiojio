//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 80
#define BLOCK_SIZE 32
#define NUM_BLOCKS (COLS/BLOCK_SIZE)

typedef struct {
    int x, y;
} Point;

void draw_block(int x, int y) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

void draw_map(char *map) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i*COLS+j] == '#') {
                draw_block(j*BLOCK_SIZE, i*BLOCK_SIZE);
            }
        }
    }
}

void generate_map(char *map) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == 0 || i == ROWS-1 || j == 0 || j == COLS-1) {
                map[i*COLS+j] = '#';
            } else {
                map[i*COLS+j] = rand() % 2? '.' : '#';
            }
        }
    }
}

int main() {
    char map[ROWS*COLS];
    generate_map(map);
    draw_map(map);
    return 0;
}