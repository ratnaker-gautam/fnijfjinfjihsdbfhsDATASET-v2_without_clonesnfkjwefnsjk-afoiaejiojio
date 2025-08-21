//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CELLS 100
#define WIDTH 2
#define HEIGHT 2

typedef struct {
    int rain;
    int sun;
} Cell;

Cell grid[NUM_CELLS][NUM_CELLS];

void print_grid() {
    int i, j;

    for (i = 0; i < NUM_CELLS; ++i) {
        for (j = 0; j < NUM_CELLS; ++j) {
            if (grid[i][j].rain)
                printf("R");
            else
                printf("%c%c", grid[i][j].sun > 75 ? 'S' : '.', '.');
        }
        printf("\n");
    }
}

void update_cell(int x, int y) {
    Cell *cell = &grid[x][y];

    cell->rain = rand() % 100;
    cell->sun = rand() % 150;
}

void spread_rain(int x, int y) {
    int i, j;

    for (i = -WIDTH; i <= WIDTH; ++i) {
        for (j = -HEIGHT; j <= HEIGHT; ++j) {
            if (i == 0 && j == 0)
                continue;

            if (x + i >= 0 && x + i < NUM_CELLS &&
                y + j >= 0 && y + j < NUM_CELLS) {
                if (grid[x + i][y + j].rain) {
                    grid[x][y].rain += rand() % 10 + 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int x, y;

    for (x = 0; x < NUM_CELLS; ++x) {
        for (y = 0; y < NUM_CELLS; ++y) {
            update_cell(x, y);
        }
    }

    for (x = 0; x < 10; ++x) {
        for (y = 0; y < 10; ++y) {
            spread_rain(x, y);
            print_grid();
            sleep(1);
            system("clear");
        }
    }

    return 0;
}