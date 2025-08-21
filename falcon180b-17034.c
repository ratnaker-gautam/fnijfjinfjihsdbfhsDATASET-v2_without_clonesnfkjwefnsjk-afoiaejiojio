//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

int map[ROWS][COLS];
int drops;
double threshold;

void init_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = 0;
        }
    }
}

void generate_drops() {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        map[x][y] = 1;
    }
}

void percolate() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == 1) {
                int neighbors = 0;
                if (i > 0 && map[i-1][j] == 1) neighbors++;
                if (i < ROWS-1 && map[i+1][j] == 1) neighbors++;
                if (j > 0 && map[i][j-1] == 1) neighbors++;
                if (j < COLS-1 && map[i][j+1] == 1) neighbors++;
                if (neighbors > 0 && rand() % 2 == 0) {
                    map[i][j] = 0;
                    count++;
                }
            }
        }
    }
    drops = count;
}

void print_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    init_map();
    generate_drops();
    percolate();
    print_map();
    printf("Drops: %d\n", drops);
    return 0;
}