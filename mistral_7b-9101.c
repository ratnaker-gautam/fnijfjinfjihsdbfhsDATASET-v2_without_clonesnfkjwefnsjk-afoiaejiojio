//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 25

bool grid[SIZE][SIZE];
bool visited[SIZE][SIZE];
int openSites = SIZE * SIZE;

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

bool percolate(int x, int y) {
    if (!is_valid(x, y) || visited[x][y] || grid[x][y] == false) {
        return false;
    }

    visited[x][y] = true;
    grid[x][y] = true;
    openSites--;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (percolate(x + i, y + j)) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    bool success = false;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] && !visited[i][j]) {
                percolate(i, j);
                if (openSites == 0) {
                    success = true;
                    break;
                }
            }
        }
        if (success) break;
    }

    print_grid();

    return 0;
}