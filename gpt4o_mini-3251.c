//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIVE 'O'
#define DEAD '.'

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int neighbor_x = x + i;
            int neighbor_y = y + j;
            if (neighbor_x >= 0 && neighbor_x < HEIGHT && neighbor_y >= 0 && neighbor_y < WIDTH) {
                if (grid[neighbor_x][neighbor_y] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char temp[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                // Rule 1 or Rule 3: Dies due to underpopulation or overpopulation
                temp[i][j] = (alive_neighbors < 2 || alive_neighbors > 3) ? DEAD : ALIVE;
            } else {
                // Rule 4: Becomes alive through reproduction
                temp[i][j] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = temp[i][j];
        }
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(NULL));

    initialize_grid(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}