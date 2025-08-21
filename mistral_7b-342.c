//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 10
#define HEIGHT 10
#define SITE_COUNT (WIDTH * HEIGHT)

typedef struct site {
    int x, y;
    bool open;
} site_t;

site_t grid[HEIGHT][WIDTH];

void print_grid(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(grid[i][j].open ? " %d" : "##");
        }
        printf("\n");
    }
}

void random_site(site_t* site) {
    do {
        site->x = rand() % WIDTH;
        site->y = rand() % HEIGHT;
    } while (grid[site->y][site->x].open);
}

bool open_site(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return false;
    }

    if (!grid[y][x].open) {
        grid[y][x].open = true;
        int count = 0;

        if (open_site(x + 1, y)) count++;
        if (open_site(x - 1, y)) count++;
        if (open_site(x, y + 1)) count++;
        if (open_site(x, y - 1)) count++;

        if (count > 0) {
            open_site(x, y);
        }

        return true;
    }

    return false;
}

int main(void) {
    srand(time(NULL));
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j].open = false;
        }
    }

    site_t site;
    for (int c = 0; c < SITE_COUNT / 2; c++) {
        random_site(&site);
        open_site(site.x, site.y);
    }

    print_grid();
    putchar('\n');

    return EXIT_SUCCESS;
}