//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// 2D array of cells
int cells[2][50][50];

// Copy cells from one array to another
void copy_cells(int from[50][50], int to[50][50]) {
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            to[i][j] = from[i][j];
        }
    }
}

// Initialize cells with random values
void init_cells() {
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            cells[0][i][j] = rand() % 2;
        }
    }
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < 50 && j >= 0 && j < 50 && (i != x || j != y) && cells[0][i][j]) {
                count++;
            }
        }
    }
    return count;
}

// Update the state of each cell
void update_cells() {
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            int neighbors = count_neighbors(i, j);
            if (cells[0][i][j]) {
                if (neighbors < 2 || neighbors > 3) {
                    cells[1][i][j] = 0;  // Dies
                } else {
                    cells[1][i][j] = 1;  // Stays alive
                }
            } else {
                if (neighbors == 3) {
                    cells[1][i][j] = 1;  // Comes to life
                } else {
                    cells[1][i][j] = 0;  // Stays dead
                }
            }
        }
    }
    copy_cells(cells[1], cells[0]);
}

void print_cells() {
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            printf("%d", cells[0][i][j]);
        }
        printf("\n");
    }
}

int main() {
    init_cells();

    // Run the game for 100 generations
    for (int i = 0; i < 100; i++) {
        update_cells();
        print_cells();
        printf("\n");
    }

    return 0;
}