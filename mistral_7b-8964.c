//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NEIGHBORS 3

typedef struct {
    int temperature;
    bool is_rainy;
} cell;

void print_grid(cell grid[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d%c", grid[x][y].temperature, x == WIDTH - 1 ? '\n' : ' ');
        }
    }
}

void initialize_grid(cell grid[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[x][y].temperature = rand() % 10 + 5;
            grid[x][y].is_rainy = false;
        }
    }
}

void simulate_weather(cell grid[WIDTH][HEIGHT]) {
    cell neighbors[NEIGHBORS][NEIGHBORS];
    int x, y, nx, ny;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int temp_sum = 0;
            int rain_count = 0;

            for (ny = y - 1; ny <= y + 1; ny++) {
                if (ny < 0 || ny >= HEIGHT) continue;

                for (nx = x - 1; nx <= x + 1; nx++) {
                    if (nx < 0 || nx >= WIDTH || (nx == x && ny == y)) continue;

                    neighbors[nx - x][ny - y] = grid[nx][ny];
                    if (grid[nx][ny].is_rainy) rain_count++;
                    temp_sum += grid[nx][ny].temperature;
                }
            }

            int avg_temp = temp_sum / (NEIGHBORS * NEIGHBORS);
            grid[x][y].temperature = avg_temp;

            if (rain_count > NEIGHBORS / 2) {
                grid[x][y].is_rainy = true;
            } else {
                grid[x][y].is_rainy = false;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    cell grid[WIDTH][HEIGHT];
    initialize_grid(grid);

    for (int i = 0; i < 10; i++) {
        simulate_weather(grid);
        print_grid(grid);
        printf("\n");
        fflush(stdout);
        sleep(1);
    }

    return 0;
}