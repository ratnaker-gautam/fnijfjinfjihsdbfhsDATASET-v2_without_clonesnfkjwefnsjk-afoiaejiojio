//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SITE_COUNT 100
#define GRID_SIZE 10
#define MAX_TRIES 1000
#define DRY_SITE 0
#define WET_SITE 1

typedef struct {
    int x, y;
} Point;

bool is_valid(int x, int y, int grid_size) {
    if (x >= 0 && x < grid_size && y >= 0 && y < grid_size)
        return true;
    return false;
}

void print_grid(bool sites[GRID_SIZE][GRID_SIZE], int grid_size) {
    int x, y;
    for (y = 0; y < grid_size; y++) {
        for (x = 0; x < grid_size; x++) {
            printf(sites[y][x] ? " . " : " O ");
        }
        printf("\n");
    }
}

bool random_site(bool sites[GRID_SIZE][GRID_SIZE], int grid_size) {
    int x, y;
    bool try_again = true;
    Point random_point;

    while (try_again) {
        random_point.x = rand() % grid_size;
        random_point.y = rand() % grid_size;

        if (is_valid(random_point.x, random_point.y, grid_size) && sites[random_point.y][random_point.x] == DRY_SITE) {
            sites[random_point.y][random_point.x] = WET_SITE;
            try_again = false;
        }
    }

    return true;
}

bool percolates(bool sites[GRID_SIZE][GRID_SIZE], int grid_size) {
    int x, y;
    bool found = false;

    for (y = 0; y < grid_size; y++) {
        for (x = 0; x < grid_size; x++) {
            if (sites[y][x] == DRY_SITE) {
                sites[y][x] = WET_SITE;
                if (y > 0 && sites[y - 1][x] == WET_SITE)
                    return true;

                if (percolates(sites, grid_size))
                    return true;

                sites[y][x] = DRY_SITE;
            }
        }
    }

    return false;
}

int main() {
    int i;
    bool sites[GRID_SIZE][GRID_SIZE];

    srand(time(NULL));

    for (i = 0; i < SITE_COUNT; i++) {
        random_site(sites, GRID_SIZE);
    }

    print_grid(sites, GRID_SIZE);

    printf("Attempting to simulate percolation %d times...\n", MAX_TRIES);

    for (i = 0; i < MAX_TRIES && !percolates(sites, GRID_SIZE); i++);

    print_grid(sites, GRID_SIZE);

    if (i >= MAX_TRIES)
        printf("Percolation did not occur within the given number of tries.\n");

    return 0;
}