//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(int grid[HEIGHT][WIDTH]);
void display(int grid[HEIGHT][WIDTH]);
void update(int grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH];
    char command;
    int running = 1;

    srand(time(NULL));
    initialize(grid);
    
    while (running) {
        display(grid);
        printf("Commands: [n]ew, [p]ause, [r]eset, [q]uit: ");
        command = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        switch (command) {
            case 'n':
                while (1) {
                    display(grid);
                    update(grid);
                    usleep(200000); // Slow down the simulation
                    if (getchar() == 'p') {
                        printf("Paused. Press any key to continue.\n");
                        getchar(); // Wait for any key
                        break;
                    }
                }
                break;

            case 'r':
                initialize(grid);
                break;

            case 'q':
                running = 0;
                break;

            default:
                printf("Invalid command.\n");
                break;
        }
    }

    printf("Exiting the Game of Life.\n");
    return 0;
}

void initialize(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // Randomly populate the grid with 0s and 1s
        }
    }
}

void display(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%s", grid[i][j] ? "■" : " ");
        }
        printf("\n");
    }
}

void update(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == 1) {
                // Cell is alive
                new_grid[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                // Cell is dead
                new_grid[i][j] = (neighbors == 3);
            }
        }
    }

    // Copy the updated grid back to the original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = x + i;
            int nj = y + j;
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                count += grid[ni][nj];
            }
        }
    }
    return count;
}