//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include<stdio.h>
#include<stdlib.h>

// Structure to represent a cell
struct Cell {
    int alive;
    int neighbors;
};

// Function to calculate the neighbors of a cell
int getNeighbors(int x, int y) {
    int neighbors = 0;
    if (x > 0) {
        neighbors += (x - 1) < 0? 0 : (x - 1) % 3 + 1;
    }
    if (y > 0) {
        neighbors += (y - 1) < 0? 0 : (y - 1) % 3 + 1;
    }
    if (x < 2) {
        neighbors += (x + 1) < 0? 0 : (x + 1) % 3 + 1;
    }
    if (y < 2) {
        neighbors += (y + 1) < 0? 0 : (y + 1) % 3 + 1;
    }
    return neighbors;
}

// Function to update the state of a cell
void updateCell(int x, int y, struct Cell *cells) {
    int aliveNeighbors = getNeighbors(x, y);
    if (cells[y*3+x].alive && aliveNeighbors == 2 ||
       !cells[y*3+x].alive && aliveNeighbors == 3) {
        cells[y*3+x].alive =!cells[y*3+x].alive;
    }
}

// Function to print the board
void printBoard(struct Cell *cells, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (cells[i*3+j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    int rows = 3, cols = 3;
    struct Cell cells[rows*cols];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cells[i*3+j].alive = rand() % 2 == 0;
        }
    }

    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < rows; j++) {
            for (int k = 0; k < cols; k++) {
                updateCell(j, k, cells);
            }
        }
        printBoard(cells, rows, cols);
    }
    return 0;
}