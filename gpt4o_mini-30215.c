//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 5
#define EMPTY '.'
#define OBSTACLE '#'
#define START 'S'
#define DESTINATION 'D'
#define PATH '*'

char grid[GRID_SIZE][GRID_SIZE];
int start_x, start_y, dest_x, dest_y;

// Function prototypes
void initialize_grid(void);
void display_grid(void);
int navigate(int x, int y);
void mark_path(int x, int y);

int main(void) {
    printf("Welcome to the GPS Navigation Simulation!\n");
    initialize_grid();
    display_grid();
    
    printf("Enter start position (x y): ");
    scanf("%d %d", &start_x, &start_y);
    
    printf("Enter destination position (x y): ");
    scanf("%d %d", &dest_x, &dest_y);

    grid[start_x][start_y] = START;
    grid[dest_x][dest_y] = DESTINATION;

    if (navigate(start_x, start_y)) {
        printf("Path from start to destination:\n");
        display_grid();
    } else {
        printf("Destination unreachable.\n");
    }
    
    return 0;
}

void initialize_grid(void) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    
    // Adding obstacles
    grid[1][2] = OBSTACLE;
    grid[2][2] = OBSTACLE;
    grid[3][1] = OBSTACLE;
    grid[4][4] = OBSTACLE;
}

void display_grid(void) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            putchar(grid[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
}

int navigate(int x, int y) {
    if (x < 0 || y < 0 || x >= GRID_SIZE || y >= GRID_SIZE) {
        return 0; // Out of bounds
    }
    
    if (grid[x][y] == DESTINATION) {
        return 1; // Destination found
    }
    
    if (grid[x][y] != EMPTY) {
        return 0; // Not a valid path
    }
    
    // Mark the current path
    grid[x][y] = PATH;

    // Move in all four directions
    if (navigate(x + 1, y) || // Down
        navigate(x - 1, y) || // Up
        navigate(x, y + 1) || // Right
        navigate(x, y - 1)) { // Left
        return 1; // Destination found in one of the directions
    }
    
    // Unmark the path if not successful
    grid[x][y] = EMPTY;
    return 0; // No path to destination
}

void mark_path(int x, int y) {
    grid[x][y] = PATH;
}