//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: Cryptic
/*
 * Cryptic Percolation Simulator v1.0
 * By: The Enigmatic Coder
 *
 * This is a cryptic simulation of the classic Percolation problem.
 * The grid is represented as a 2D char array, each cell being either '0' for empty or '1' for occupied.
 * The percolation process is simulated by randomly filling cells with water,
 * and tracking the progress of the water as it spreads through the grid.
 *
 * Compile with: gcc -o cryptic_percolation cryptic_percolation.c -Wall -Wextra -pedantic
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 31
#define GRID_SIZE WIDTH * HEIGHT

char grid[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int x, y, num_filled;

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            printf("%c ", grid[i][j]);
        printf("\n");
    }
}

int is_valid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

void fill_cell(int x, int y) {
    if (is_valid(x, y) && !visited[y][x] && grid[y][x] == '0') {
        visited[y][x] = 1;
        grid[y][x] = '1';
        num_filled++;

        if (y > 0 && grid[y - 1][x] == '0')
            fill_cell(x, y - 1);
        if (y < HEIGHT - 1 && grid[y + 1][x] == '0')
            fill_cell(x, y + 1);
        if (x > 0 && grid[y][x - 1] == '0')
            fill_cell(x - 1, y);
        if (x < WIDTH - 1 && grid[y][x + 1] == '0')
            fill_cell(x + 1, y);
    }
}

void random_fill() {
    srand(time(NULL));

    while (num_filled < GRID_SIZE / 2) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        fill_cell(x, y);
    }
}

void check_percolation() {
    int top = 0;
    int bottom = HEIGHT - 1;

    for (x = 0; x < WIDTH; x++) {
        if (grid[bottom][x] == '1') {
            for (y = 0; y < HEIGHT; y++) {
                if (grid[y][x] == '0') {
                    grid[y][x] = '1';
                    if (y > top)
                        top = y;
                }
            }
            if (top == bottom) {
                print_grid();
                printf("Percolation occurs at (%d, %d)\n", x, y);
                return;
            }
            grid[y][x] = '0';
        }
    }
}

int main() {
    int i;

    for (i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = '0';

    random_fill();
    check_percolation();

    return 0;
}