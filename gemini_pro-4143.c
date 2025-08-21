//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants:
#define X_SIZE 100
#define Y_SIZE 100

// Structures:
typedef enum { ALIVE, DEAD } cell_state;

typedef struct {
    cell_state state;
    int neighbors;
} cell;

// Prototypes:
void initialize_grid(cell grid[X_SIZE][Y_SIZE]);
void print_grid(cell grid[X_SIZE][Y_SIZE]);
void update_grid(cell grid[X_SIZE][Y_SIZE]);

// Main Function:
int main() {
    srand(time(NULL));
    cell grid[X_SIZE][Y_SIZE];

    initialize_grid(grid);
    print_grid(grid);

    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        print_grid(grid);
    }

    return 0;
}

// Initialize the grid with random cells:
void initialize_grid(cell grid[X_SIZE][Y_SIZE]) {
    for (int x = 0; x < X_SIZE; x++) {
        for (int y = 0; y < Y_SIZE; y++) {
            grid[x][y].state = rand() % 2 ? ALIVE : DEAD;
            grid[x][y].neighbors = 0;
        }
    }
}

// Print the grid to the console:
void print_grid(cell grid[X_SIZE][Y_SIZE]) {
    for (int x = 0; x < X_SIZE; x++) {
        for (int y = 0; y < Y_SIZE; y++) {
            printf("%c", grid[x][y].state == ALIVE ? 'O' : ' ');
        }
        printf("\n");
    }
    printf("\n");
}

// Update the grid based on the rules of the Game of Life:
void update_grid(cell grid[X_SIZE][Y_SIZE]) {
    // Calculate the number of neighbors for each cell:
    for (int x = 0; x < X_SIZE; x++) {
        for (int y = 0; y < Y_SIZE; y++) {
            grid[x][y].neighbors = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < X_SIZE && ny >= 0 && ny < Y_SIZE) {
                        grid[x][y].neighbors += grid[nx][ny].state == ALIVE;
                    }
                }
            }
        }
    }

    // Update the state of each cell:
    for (int x = 0; x < X_SIZE; x++) {
        for (int y = 0; y < Y_SIZE; y++) {
            if (grid[x][y].state == ALIVE) {
                if (grid[x][y].neighbors < 2 || grid[x][y].neighbors > 3) {
                    grid[x][y].state = DEAD;
                }
            } else {
                if (grid[x][y].neighbors == 3) {
                    grid[x][y].state = ALIVE;
                }
            }
        }
    }
}