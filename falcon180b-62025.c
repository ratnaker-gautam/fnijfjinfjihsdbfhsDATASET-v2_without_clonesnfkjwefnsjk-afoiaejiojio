//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROP_RATE 0.5
#define BOTTOM_ROW HEIGHT - 1

typedef struct {
    int x, y;
} Cell;

Cell grid[HEIGHT][WIDTH];
int num_drops;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].x = rand() % 2;
            grid[i][j].y = 0;
        }
    }
}

void display_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].x == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (grid[x - 1][y].x == 1) count++;
    if (grid[x + 1][y].x == 1) count++;
    if (grid[x][y - 1].x == 1) count++;
    if (grid[x][y + 1].x == 1) count++;
    return count;
}

void percolate_row(int y) {
    for (int x = 0; x < WIDTH; x++) {
        grid[y][x].y = 1;
    }
}

int main() {
    init_grid();
    int x, y;
    int drops = 0;

    while (drops < num_drops) {
        display_grid();
        printf("Drops: %d\n", drops);
        printf("Press Enter to drop water...\n");
        scanf("%d %d", &x, &y);
        if (grid[y][x].x == 0) {
            grid[y][x].x = 1;
            if (y == BOTTOM_ROW) {
                percolate_row(y);
            }
            drops++;
        }
    }

    return 0;
}