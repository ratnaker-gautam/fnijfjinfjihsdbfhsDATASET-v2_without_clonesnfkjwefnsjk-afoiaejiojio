//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define CELLS_COUNT (WIDTH * HEIGHT)
#define RULE 90

typedef struct {
    uint8_t state;
    uint8_t neighbor_count;
} cell;

void print_grid(cell grid[WIDTH][HEIGHT]) {
    int x, y;

    printf("\033[1;1H"); // Move the cursor to home position
    printf("\033[2J"); // Clear the terminal

    for(y = 0; y < HEIGHT; y++) {
        for(x = 0; x < WIDTH; x++) {
            printf("%c", (grid[x][y].state == 0) ? '.' : '#');
            if((x + y) % 20 == 0 && x < WIDTH - 1)
                printf(" ");
        }
        printf("\n");
    }
}

void next_generation(cell grid[WIDTH][HEIGHT]) {
    cell new_grid[WIDTH][HEIGHT];

    int x, y, nx, ny, neighbor_count;

    for(y = 0; y < HEIGHT; y++) {
        for(x = 0; x < WIDTH; x++) {
            neighbor_count = 0;

            for(ny = y - 1; ny <= y + 1; ny++) {
                if(ny < 0 || ny >= HEIGHT) continue;

                for(nx = x - 1; nx <= x + 1; nx++) {
                    if(nx < 0 || nx >= WIDTH || (nx == x && ny == y)) continue;

                    neighbor_count += grid[nx][ny].state;
                }
            }

            new_grid[x][y].state = RULE == 90 ? (grid[x][y].state + neighbor_count) % 2 : (grid[x][y].state && neighbor_count > 2) || (!grid[x][y].state && neighbor_count == 3);
            new_grid[x][y].neighbor_count = neighbor_count;
        }
    }

    memcpy(grid, new_grid, CELLS_COUNT * sizeof(cell));
}

int main() {
    srand(time(NULL));

    cell grid[WIDTH][HEIGHT];

    int x, y;

    for(y = 0; y < HEIGHT; y++) {
        for(x = 0; x < WIDTH; x++) {
            grid[x][y].state = rand() % 2;
        }
    }

    for(int i = 0; i < 20; i++) {
        print_grid(grid);
        usleep(50000); // Sleep for 50ms to slow down the simulation
        next_generation(grid);
    }

    return 0;
}