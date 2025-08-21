//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(char grid[WIDTH][HEIGHT]) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = (rand() % 2) ? '*' : ' ';
        }
    }
}

void display(char grid[WIDTH][HEIGHT]) {
    system("clear"); // clear the terminal screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[x][y]);
        }
        printf("\n");
    }
}

int count_neighbors(char grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (!(i == 0 && j == 0)) { // skip the cell itself
                int nx = (x + i + WIDTH) % WIDTH; // wrap around
                int ny = (y + j + HEIGHT) % HEIGHT; // wrap around
                count += (grid[nx][ny] == '*') ? 1 : 0;
            }
        }
    }
    return count;
}

void update(char grid[WIDTH][HEIGHT]) {
    char new_grid[WIDTH][HEIGHT];

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int neighbors = count_neighbors(grid, x, y);

            if (grid[x][y] == '*' && (neighbors < 2 || neighbors > 3)) {
                new_grid[x][y] = ' '; // cell dies
            } else if (grid[x][y] == ' ' && neighbors == 3) {
                new_grid[x][y] = '*'; // cell becomes alive
            } else {
                new_grid[x][y] = grid[x][y]; // remains the same
            }
        }
    }

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = new_grid[x][y];
        }
    }
}

int main() {
    char grid[WIDTH][HEIGHT];
    srand(time(NULL));

    initialize(grid);

    while (1) {
        display(grid);
        update(grid);
        usleep(200000); // sleep for 0.2 seconds
    }

    return 0;
}