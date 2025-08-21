//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 50
#define TOTAL_CELLS (WIDTH * HEIGHT)

// Cell structure
typedef struct {
    int x, y;
    int state; // 0 = dead, 1 = alive
} Cell;

// Game of Life rules
void evolve(Cell cells[TOTAL_CELLS]) {
    for (int i = 0; i < TOTAL_CELLS; i++) {
        int count = 0;
        for (int j = 0; j < TOTAL_CELLS; j++) {
            if (cells[j].state == 1 && (j != i)) {
                int xdiff = cells[j].x - cells[i].x;
                int ydiff = cells[j].y - cells[i].y;
                if (xdiff == 1 || xdiff == -1 || ydiff == 1 || ydiff == -1) {
                    count++;
                }
            }
        }
        if (count < 2 || count > 3) {
            cells[i].state = 0;
        } else if (count == 3) {
            cells[i].state = 1;
        }
    }
}

// Print the game board
void printBoard(Cell cells[TOTAL_CELLS]) {
    for (int i = 0; i < TOTAL_CELLS; i++) {
        if (cells[i].state == 1) {
            printf("* ");
        } else {
            printf("  ");
        }
        if ((i + 1) % WIDTH == 0) {
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Initialize the game board
    Cell cells[TOTAL_CELLS];
    for (int i = 0; i < TOTAL_CELLS; i++) {
        cells[i].x = i % WIDTH;
        cells[i].y = i / WIDTH;
        cells[i].state = 0;
    }

    // Set the initial state of the game
    cells[125].state = 1;
    cells[126].state = 1;
    cells[127].state = 1;
    cells[128].state = 1;

    // Evolve the game board
    for (int i = 0; i < 50; i++) {
        evolve(cells);
        printBoard(cells);
        sleep(1);
    }

    return 0;
}