//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_TIME 100

// Define structure for each cell
typedef struct {
    int row;
    int col;
    int time;
} Cell;

// Function prototypes
void generate_grid(Cell grid[MAX_ROWS][MAX_COLS]);
void print_grid(Cell grid[MAX_ROWS][MAX_COLS]);
void simulate_traffic(Cell grid[MAX_ROWS][MAX_COLS], int time_interval);

int main() {
    Cell grid[MAX_ROWS][MAX_COLS];
    generate_grid(grid);
    printf("Initial grid:\n");
    print_grid(grid);

    int time_interval = 1;
    while (time_interval <= MAX_TIME) {
        printf("Simulating traffic for %d seconds...\n", time_interval);
        simulate_traffic(grid, time_interval);
        printf("Grid after %d seconds:\n", time_interval);
        print_grid(grid);
        time_interval += 1;
    }

    return 0;
}

void generate_grid(Cell grid[MAX_ROWS][MAX_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
            grid[i][j].time = rand() % (MAX_TIME - 1) + 1;
        }
    }
}

void print_grid(Cell grid[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", grid[i][j].time);
        }
        printf("\n");
    }
}

void simulate_traffic(Cell grid[MAX_ROWS][MAX_COLS], int time_interval) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j].time <= time_interval) {
                grid[i][j].time += 1;
            } else {
                grid[i][j].time = 1;
            }
        }
    }
}