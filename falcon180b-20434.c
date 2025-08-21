//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define N 1000

// Function to initialize the grid with water at the top
void initialize(char grid[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = (i == 0)? 'W' : 'B';
        }
    }
}

// Function to print the current state of the grid
void print_grid(char grid[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is open
int is_open(char grid[HEIGHT][WIDTH], int x, int y) {
    return (grid[y][x] == 'B');
}

// Function to check if a cell is full
int is_full(char grid[HEIGHT][WIDTH], int x, int y) {
    return (grid[y][x] == 'W');
}

// Function to check if a cell is on the boundary
int is_boundary(int x, int y) {
    return ((x == 0) || (x == WIDTH - 1) || (y == 0) || (y == HEIGHT - 1));
}

// Function to randomly choose a neighboring cell
int choose_neighbor(int x, int y) {
    int dx, dy;
    dx = rand() % 3 - 1;
    dy = rand() % 3 - 1;
    while ((dx == 0 && dy == 0) || is_boundary(x + dx, y + dy)) {
        dx = rand() % 3 - 1;
        dy = rand() % 3 - 1;
    }
    return (x + dx) + (y + dy) * WIDTH;
}

// Function to simulate percolation
void percolate(char grid[HEIGHT][WIDTH], int num_drops) {
    int x, y, count = 0;
    srand(time(0));
    while (count < num_drops) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        if (is_open(grid, x, y)) {
            grid[y][x] = 'W';
            count++;
        }
    }
}

// Function to count the number of drops that percolate through the grid
int count_drops(char grid[HEIGHT][WIDTH]) {
    int x, y, count = 0;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 'W') {
                count++;
            }
        }
    }
    return count;
}

int main() {
    char grid[HEIGHT][WIDTH];
    int num_drops, drops_through;
    initialize(grid);
    percolate(grid, N);
    printf("Initial grid:\n");
    print_grid(grid);
    drops_through = count_drops(grid);
    printf("Number of drops through the grid: %d\n", drops_through);
    return 0;
}