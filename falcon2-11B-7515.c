//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>

void displayGrid(int grid[][20], int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%2d ", grid[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration(int grid[][20], int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            int liveNeighbors = 0;
            int x = j - 1;
            int y = i - 1;
            while (x >= 0 && y >= 0) {
                if (grid[y][x] == 1) {
                    liveNeighbors++;
                }
                x--;
                y--;
            }
            x = j + 1;
            y = i - 1;
            while (x < width && y >= 0) {
                if (grid[y][x] == 1) {
                    liveNeighbors++;
                }
                x++;
                y--;
            }
            x = j + 1;
            y = i;
            while (x < width && y < height) {
                if (grid[y][x] == 1) {
                    liveNeighbors++;
                }
                x++;
                y++;
            }
            x = j - 1;
            y = i;
            while (x >= 0 && y < height) {
                if (grid[y][x] == 1) {
                    liveNeighbors++;
                }
                x--;
                y++;
            }
            if (grid[i][j] == 1 && liveNeighbors < 2 || grid[i][j] == 0 && liveNeighbors == 3) {
                grid[i][j] = 0;
            } else {
                grid[i][j] = 1;
            }
        }
    }
}

int main() {
    int grid[20][20];
    int i, j;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            grid[i][j] = 0;
        }
    }
    grid[10][10] = 1;
    grid[9][9] = 1;
    grid[8][9] = 1;
    grid[9][8] = 1;
    grid[8][8] = 1;
    grid[7][9] = 1;
    grid[7][8] = 1;
    grid[6][9] = 1;
    grid[6][8] = 1;
    grid[5][9] = 1;
    grid[5][8] = 1;
    grid[4][9] = 1;
    grid[4][8] = 1;
    grid[3][9] = 1;
    grid[3][8] = 1;
    grid[2][9] = 1;
    grid[2][8] = 1;
    grid[1][9] = 1;
    grid[1][8] = 1;
    grid[0][9] = 1;
    grid[0][8] = 1;
    grid[0][7] = 1;
    grid[0][6] = 1;
    grid[0][5] = 1;
    grid[0][4] = 1;
    grid[0][3] = 1;
    grid[0][2] = 1;
    grid[0][1] = 1;
    grid[0][0] = 1;
    displayGrid(grid, 20, 20);
    for (i = 0; i < 100; i++) {
        nextGeneration(grid, 20, 20);
        printf("\nGeneration %d:\n", i + 1);
        displayGrid(grid, 20, 20);
    }
    return 0;
}