//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE '#'
#define DEAD '.'

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void display_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_live_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int neighbor_x = x + i;
            int neighbor_y = y + j;
            if (neighbor_x >= 0 && neighbor_x < HEIGHT && 
                neighbor_y >= 0 && neighbor_y < WIDTH && 
                grid[neighbor_x][neighbor_y] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int live_neighbors = count_live_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                new_grid[i][j] = (live_neighbors < 2 || live_neighbors > 3) ? DEAD : ALIVE;
            } else {
                new_grid[i][j] = (live_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(grid, new_grid, sizeof(new_grid));
}

void clear_screen() {
    printf("\033[H\033[J");
}

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(NULL));

    initialize_grid(grid);

    while (1) {
        clear_screen();
        display_grid(grid);
        update_grid(grid);
        usleep(200000); // Delay for 200 ms
    }

    return 0;
}