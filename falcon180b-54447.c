//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 80
#define MAX_ROOMS 50

enum {
    WALL,
    FLOOR
};

void generate_map(char map[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = WALL;
        }
    }

    int num_rooms = rand() % MAX_ROOMS + 1;

    for (i = 0; i < num_rooms; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        int w = rand() % 10 + 5;
        int h = rand() % 10 + 5;

        if (x + w > ROWS) {
            w = ROWS - x - 1;
        }

        if (y + h > COLS) {
            h = COLS - y - 1;
        }

        for (int k = 0; k < h; k++) {
            for (int l = 0; l < w; l++) {
                map[x + k][y + l] = FLOOR;
            }
        }
    }
}

void print_map(const char map[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (map[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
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