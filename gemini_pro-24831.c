//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_X 80
#define MAX_Y 24

typedef struct {
    char cells[MAX_X][MAX_Y];
    int x;
    int y;
} Universe;

Universe universe;

void init_universe() {
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            universe.cells[i][j] = ' ';
        }
    }
}

void print_universe() {
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            printf("%c", universe.cells[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = (x + i + MAX_X) % MAX_X;
            int ny = (y + j + MAX_Y) % MAX_Y;
            if (universe.cells[nx][ny] == '*') {
                count++;
            }
        }
    }
    return count;
}

void update_universe() {
    char next_cells[MAX_X][MAX_Y];
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            int neighbors = count_neighbors(i, j);
            if (universe.cells[i][j] == '*') {
                if (neighbors == 2 || neighbors == 3) {
                    next_cells[i][j] = '*';
                } else {
                    next_cells[i][j] = ' ';
                }
            } else {
                if (neighbors == 3) {
                    next_cells[i][j] = '*';
                } else {
                    next_cells[i][j] = ' ';
                }
            }
        }
    }
    memcpy(universe.cells, next_cells, sizeof(universe.cells));
}

int main() {
    init_universe();
    print_universe();
    while (1) {
        update_universe();
        print_universe();
        getchar();
    }
    return 0;
}