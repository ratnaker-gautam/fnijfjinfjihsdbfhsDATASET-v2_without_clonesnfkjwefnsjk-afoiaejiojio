//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 50

// Define the cell structure
typedef struct {
    int x;
    int y;
    int age;
    int alive;
} Cell;

// Initialize the grid with random cells
void init_grid(Cell grid[][HEIGHT]) {
    for(int i=0; i<WIDTH; i++) {
        for(int j=0; j<HEIGHT; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].age = 0;
            grid[i][j].alive = rand() % 2;
        }
    }
}

// Print the grid
void print_grid(Cell grid[][HEIGHT]) {
    for(int i=0; i<WIDTH; i++) {
        for(int j=0; j<HEIGHT; j++) {
            if(grid[i][j].alive) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Count the number of alive neighbors
int count_neighbors(Cell grid[][HEIGHT], int x, int y) {
    int count = 0;
    for(int i=-1; i<=1; i++) {
        for(int j=-1; j<=1; j++) {
            if((i+x) >= 0 && (i+x) < WIDTH && (j+y) >= 0 && (j+y) < HEIGHT) {
                if(grid[i+x][j+y].alive) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Update the grid
void update_grid(Cell grid[][HEIGHT]) {
    for(int i=0; i<WIDTH; i++) {
        for(int j=0; j<HEIGHT; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if(grid[i][j].alive) {
                if(neighbors < 2) {
                    grid[i][j].alive = 0;
                }
            } else {
                if(neighbors == 3) {
                    grid[i][j].alive = 1;
                }
            }
            grid[i][j].age++;
        }
    }
}

// Main function
int main() {
    Cell grid[WIDTH][HEIGHT];
    init_grid(grid);

    while(1) {
        print_grid(grid);
        update_grid(grid);
        usleep(100000);
    }

    return 0;
}