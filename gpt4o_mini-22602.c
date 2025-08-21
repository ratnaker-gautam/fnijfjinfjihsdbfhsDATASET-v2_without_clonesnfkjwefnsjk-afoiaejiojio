//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define P 20
#define Q 20

void init_grid(int grid[P][Q]);
void display(int grid[P][Q]);
void update_grid(int grid[P][Q]);
int count_neighbors(int grid[P][Q], int x, int y);
void copy_grid(int source[P][Q], int destination[P][Q]);

int main() {
    int grid[P][Q], temp[P][Q];
    init_grid(grid);

    while (1) {
        printf("\033[H\033[J"); // Clear screen
        display(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 ms
    }

    return 0;
}

void init_grid(int grid[P][Q]) {
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < Q; j++) {
            grid[i][j] = rand() % 2; // Randomly fill grid with 0s and 1s
        }
    }
}

void display(int grid[P][Q]) {
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < Q; j++) {
            printf("%s", grid[i][j] ? "■" : " "); // Alive or dead
        }
        printf("\n");
    }
    printf("\n");
}

void update_grid(int grid[P][Q]) {
    int temp[P][Q];
    copy_grid(grid, temp);
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < Q; j++) {
            int neighbors = count_neighbors(temp, i, j);
            // Apply Conway's rules
            if (temp[i][j] && (neighbors < 2 || neighbors > 3)) {
                grid[i][j] = 0; // Underpopulation or overpopulation
            } else if (!temp[i][j] && neighbors == 3) {
                grid[i][j] = 1; // Reproduction
            }
        }
    }
}

int count_neighbors(int grid[P][Q], int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < P && j >= 0 && j < Q) {
                if (!(i == x && j == y)) {
                    count += grid[i][j];
                }
            }
        }
    }
    return count;
}

void copy_grid(int source[P][Q], int destination[P][Q]) {
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < Q; j++) {
            destination[i][j] = source[i][j];
        }
    }
}