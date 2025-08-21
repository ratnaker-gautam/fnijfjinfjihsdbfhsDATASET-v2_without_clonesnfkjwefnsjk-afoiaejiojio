//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 101
#define HEIGHT 101
#define SITE_COUNT (WIDTH * HEIGHT)

unsigned char grid[HEIGHT][WIDTH];
int open_sites = SITE_COUNT;
int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

void print_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j)
            printf(grid[i][j] == 1 ? "%c" : ".");
        putchar('\n');
    }
}

bool percolate() {
    for (int j = 0; j < WIDTH; ++j) {
        if (grid[HEIGHT - 1][j] == 1)
            return true;
    }
    return false;
}

bool fill_site(int r, int c) {
    if (r < 0 || r >= HEIGHT || c < 0 || c >= WIDTH)
        return false;

    if (grid[r][c] == 1)
        return false;

    grid[r][c] = 1;
    open_sites--;

    for (int i = 0; i < 4; ++i) {
        int next_r = r + dr[i];
        int next_c = c + dc[i];
        if (fill_site(next_r, next_c))
            open_sites--;
    }

    return true;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            grid[i][j] = rand() % 2;

    print_grid();

    while (open_sites > 0 && !percolate()) {
        int r = rand() % HEIGHT;
        int c = rand() % WIDTH;
        fill_site(r, c);
        print_grid();
        putchar('\n');
    }

    print_grid();
    printf("Percolation occurs at %d open sites.\n", open_sites);

    return 0;
}