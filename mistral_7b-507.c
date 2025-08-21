//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

bool grid[SIZE][SIZE];
int open_sites = SIZE * SIZE;

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void add_water(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (grid[x][y] == false) {
        grid[x][y] = true;
        open_sites--;
        if (x > 0 && grid[x-1][y] == false) {
            add_water(x-1, y);
        }
        if (x < SIZE-1 && grid[x+1][y] == false) {
            add_water(x+1, y);
        }
        if (y > 0 && grid[x][y-1] == false) {
            add_water(x, y-1);
        }
        if (y < SIZE-1 && grid[x][y+1] == false) {
            add_water(x, y+1);
        }
    }
}

bool percolation_test() {
    srand(time(NULL));
    for (int i = 0; i < open_sites/2; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        add_water(x, y);
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[SIZE-1][j] == false) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = false;
        }
    }

    bool result = percolation_test();

    printf("Percolation Test Result: %s\n", result ? "Passed" : "Failed");
    print_grid();

    return 0;
}