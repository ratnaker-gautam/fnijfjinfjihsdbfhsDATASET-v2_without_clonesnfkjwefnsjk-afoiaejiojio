//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define DELAY 100000L

char grid[HEIGHT][WIDTH];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? '*' : ' ';
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && (i != x || j != y) && grid[i][j] == '*') {
                count++;
            }
        }
    }
    return count;
}

void update_grid() {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == '*' && (neighbors == 2 || neighbors == 3)) {
                new_grid[i][j] = '*';
            } else if (grid[i][j] == ' ' && neighbors == 3) {
                new_grid[i][j] = '*';
            } else {
                new_grid[i][j] = ' ';
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    init_grid();
    while (1) {
        print_grid();
        update_grid();
        usleep(DELAY);
    }
    return 0;
}