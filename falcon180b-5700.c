//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 5

// Function to initialize the grid with walls
void init_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '#';
        }
    }
}

// Function to randomly select a drop location
int get_random_location(int height, int width) {
    return rand() % height * width;
}

// Function to check if a location is valid
int is_valid_location(int x, int y, char grid[HEIGHT][WIDTH]) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }
    if (grid[y][x]!= '#') {
        return 0;
    }
    return 1;
}

// Function to simulate a drop at a given location
void simulate_drop(int x, int y, char grid[HEIGHT][WIDTH]) {
    grid[y][x] = '*';
}

// Function to check if a drop will percolate
int will_percolate(int x, int y, char grid[HEIGHT][WIDTH]) {
    if (x < 1 || x >= WIDTH - 1 || y < 1 || y >= HEIGHT - 1) {
        return 0;
    }
    if (grid[y][x] == '*') {
        return 1;
    }
    return 0;
}

// Function to simulate percolation at a given location
void percolate(int x, int y, char grid[HEIGHT][WIDTH]) {
    grid[y][x] = '.';
}

// Function to print the grid
void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char grid[HEIGHT][WIDTH];
    init_grid(grid);

    int drops = 0;
    while (drops < DROPS) {
        int x = get_random_location(HEIGHT, WIDTH);
        int y = 0;
        while (y < HEIGHT &&!is_valid_location(x, y, grid)) {
            y++;
        }
        if (y == HEIGHT) {
            continue;
        }
        simulate_drop(x, y, grid);
        drops++;

        int percolations = 0;
        while (percolations < THRESHOLD) {
            int nx = x + rand() % 3 - 1;
            int ny = y + rand() % 3 - 1;
            if (will_percolate(nx, ny, grid)) {
                percolate(nx, ny, grid);
                percolations++;
            }
        }
    }

    printf("Simulation complete!\n");
    print_grid(grid);

    return 0;
}