//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int grid[WIDTH][HEIGHT];
const char *shapes[] = {"O", ".", "X"};
const char *messages[] = {
    "Rain falls...",
    "Water percolates...",
    "Grid initialized.",
    "Water droplets present.",
    "No water droplets present.",
};

void print_grid() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("%s", shapes[grid[x][y]]);
            if (y < HEIGHT - 1)
                printf(" ");
        }
        printf("\n");
    }
}

int rand_in_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void fill_randomly(int density) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = rand() % 100 < density;
        }
    }
}

int is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

int connects(int x, int y) {
    if (!is_valid(x, y))
        return 0;

    int connections = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx, ny = y + dy;

            if (dx == 0 && dy == 0)
                continue;

            connections += grid[nx][ny];
        }
    }

    return connections > 1;
}

void simulate_rain() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            if (!grid[x][y]) {
                grid[x][y] = 1;
                if (connects(x, y)) {
                    printf("%s\n", messages[2]);
                    for (int dx = -1; dx <= 1; dx++) {
                        for (int dy = -1; dy <= 1; dy++) {
                            int nx = x + dx, ny = y + dy;
                            if (is_valid(nx, ny) && grid[nx][ny]) {
                                grid[nx][ny] = 1;
                                printf("%s\n", messages[3]);
                                print_grid();
                                simulate_rain();
                                grid[nx][ny] = 0;
                            }
                        }
                    }
                    printf("%s\n", messages[1]);
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    printf("%s\n", messages[0]);
    fill_randomly(50);
    print_grid();

    simulate_rain();

    return 0;
}