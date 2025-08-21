//Falcon-180B DATASET v1.0 Category: Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_MINES 10

int map[MAX_ROWS][MAX_COLS];
int num_mines = 0;

void init_map() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            map[i][j] = 0;
        }
    }
}

void place_mines() {
    for (int i = 0; i < NUM_MINES; i++) {
        int x, y;
        do {
            x = rand() % MAX_ROWS;
            y = rand() % MAX_COLS;
        } while (map[x][y] == 1);
        map[x][y] = -1;
        num_mines++;
    }
}

void print_map() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (map[i][j] == -1) {
                printf("*");
            } else if (map[i][j] == 1) {
                printf("X");
            } else {
                printf("%d", map[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    init_map();
    place_mines();
    print_map();
    return 0;
}