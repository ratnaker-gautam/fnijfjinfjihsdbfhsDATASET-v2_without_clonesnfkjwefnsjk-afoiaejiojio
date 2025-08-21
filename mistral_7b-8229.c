//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 31

typedef struct {
    bool grid[WIDTH][HEIGHT];
    int open_sites;
} Percolation;

void print_board(Percolation *perc) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf(perc->grid[j][i] ? "Site %c is open\n" : "Site %c is blocked\n", 'A' + j);
        }
        printf("\n");
    }
}

bool is_valid_site(int x, int y, Percolation *perc) {
    return x > 0 && x < WIDTH && y > 0 && y < HEIGHT && !perc->grid[x][y];
}

void connect_neighbours(int x, int y, Percolation *perc) {
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            int new_x = x + i, new_y = y + j;
            if (is_valid_site(new_x, new_y, perc)) {
                perc->grid[new_x][new_y] = true;
                perc->open_sites--;
                connect_neighbours(new_x, new_y, perc);
            }
        }
    }
}

bool percolates(Percolation *perc) {
    return perc->grid[0][0];
}

int main() {
    srand(time(NULL));

    Percolation percolation = {.open_sites = WIDTH * HEIGHT};

    for (int i = 0; i < WIDTH && percolation.open_sites > 0; ++i) {
        int x = rand() % WIDTH, y = rand() % HEIGHT;
        if (is_valid_site(x, y, &percolation)) {
            percolation.grid[x][y] = true;
            connect_neighbours(x, y, &percolation);
        }
    }

    print_board(&percolation);
    printf(percolates(&percolation) ? "Percolation occurred!\n" : "No percolation occurred.\n");

    return 0;
}