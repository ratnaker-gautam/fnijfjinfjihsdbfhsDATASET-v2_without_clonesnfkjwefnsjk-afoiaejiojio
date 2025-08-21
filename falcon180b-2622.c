//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 // size of the grid

// structure to represent a cell in the grid
typedef struct {
    int x, y;
    int age;
    int alive;
} Cell;

// function to initialize the grid with random cells
void init_grid(Cell grid[SIZE][SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].age = rand() % 100;
            grid[i][j].alive = rand() % 2;
        }
    }
}

// function to print the grid
void print_grid(Cell grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j].alive) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// function to count the number of alive neighbors of a cell
int count_neighbors(Cell grid[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[nx][ny].alive) {
                count++;
            }
        }
    }
    return count;
}

// function to update the grid
void update_grid(Cell grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = count_neighbors(grid, i, j);
            if (grid[i][j].alive) {
                if (count < 2 || count > 3) {
                    grid[i][j].alive = 0;
                }
            } else {
                if (count == 3) {
                    grid[i][j].alive = 1;
                }
            }
        }
    }
}

// main function to run the game of life
int main() {
    Cell grid[SIZE][SIZE];
    init_grid(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(100000); // sleep for 100 milliseconds
    }

    return 0;
}