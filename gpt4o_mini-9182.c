//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 1
#define BLOCKED 0
#define TRUE 1
#define FALSE 0

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int visited[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

void initialize_grid(PercolationGrid* pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = (rand() % 2); // Randomly set to OPEN or BLOCKED
            pg->visited[i][j] = 0; // Initialize visited array
        }
    }
}

void print_grid(PercolationGrid* pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (pg->grid[i][j] == OPEN)
                printf("O ");
            else
                printf("X ");
        }
        printf("\n");
    }
}

int is_valid(Point p) {
    return (p.x >= 0 && p.x < GRID_SIZE && p.y >= 0 && p.y < GRID_SIZE);
}

int has_path(PercolationGrid* pg, Point start, Point end) {
    if (!is_valid(start) || pg->grid[start.x][start.y] == BLOCKED || pg->visited[start.x][start.y] == TRUE) {
        return FALSE;
    }
    
    pg->visited[start.x][start.y] = TRUE;

    if (start.x == end.x && start.y == end.y) {
        return TRUE; // Reached the bottom!
    }

    Point moves[] = {
        {start.x + 1, start.y}, // down
        {start.x - 1, start.y}, // up
        {start.x, start.y + 1}, // right
        {start.x, start.y - 1}  // left
    };

    for (int i = 0; i < 4; i++) {
        if (has_path(pg, moves[i], end)) {
            return TRUE;
        }
    }
    return FALSE;
}

void reset_visited(PercolationGrid* pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->visited[i][j] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    
    PercolationGrid pg;
    initialize_grid(&pg);
    
    printf("Percolation Grid:\n");
    print_grid(&pg);
    
    Point start = {0, 0}; // Start at the top-left corner
    Point end = {GRID_SIZE - 1, 0}; // Aim to reach the bottom row
    
    if (has_path(&pg, start, end)) {
        printf("Water can percolate from top to bottom!\n");
    } else {
        printf("Water cannot percolate from top to bottom!\n");
    }

    // Check each column
    for (int col = 0; col < GRID_SIZE; col++) {
        reset_visited(&pg); // Reset visited before the next check
        if (has_path(&pg, (Point){0, col}, (Point){GRID_SIZE - 1, col})) {
            printf("Column %d: Water can percolate!\n", col);
        } else {
            printf("Column %d: Water cannot percolate!\n", col);
        }
    }
    
    return 0;
}