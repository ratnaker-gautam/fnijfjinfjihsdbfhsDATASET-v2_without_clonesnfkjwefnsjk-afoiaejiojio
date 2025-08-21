//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define EMPTY 0
#define WATER 1
#define BLOCKED 2

typedef struct {
    int grid[SIZE][SIZE];
    int is_percolating;
} PercolationSystem;

void initialize_grid(PercolationSystem *sys) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            sys->grid[i][j] = EMPTY;
    sys->is_percolating = 0;
}

void print_grid(PercolationSystem *sys) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (sys->grid[i][j] == EMPTY)
                printf(".");
            else if (sys->grid[i][j] == WATER)
                printf("W");
            else
                printf("#");
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void flood_fill(PercolationSystem *sys, int x, int y) {
    if (!is_valid(x, y) || sys->grid[x][y] != WATER)
        return;

    sys->grid[x][y] = BLOCKED;

    flood_fill(sys, x + 1, y);
    flood_fill(sys, x - 1, y);
    flood_fill(sys, x, y + 1);
    flood_fill(sys, x, y - 1);
}

void generate_water(PercolationSystem *sys, float density) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            if ((float)rand() / RAND_MAX < density)
                sys->grid[i][j] = WATER;
        }
}

void check_percolation(PercolationSystem *sys) {
    for (int j = 0; j < SIZE; j++) {
        if (sys->grid[0][j] == WATER) {
            flood_fill(sys, 0, j);
        }
    }

    for (int j = 0; j < SIZE; j++) {
        if (sys->grid[SIZE - 1][j] == BLOCKED) {
            sys->is_percolating = 1;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    
    PercolationSystem sys;
    initialize_grid(&sys);
    
    float density;
    printf("Enter water density (0.0 - 1.0): ");
    scanf("%f", &density);
    
    generate_water(&sys, density);
    printf("Generated Grid:\n");
    print_grid(&sys);
    
    check_percolation(&sys);
    
    if (sys.is_percolating)
        printf("The system percolates!\n");
    else
        printf("The system does not percolate.\n");
    
    return 0;
}