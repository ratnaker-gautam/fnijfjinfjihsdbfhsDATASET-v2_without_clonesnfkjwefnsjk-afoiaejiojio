//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 5
#define COLS 5

// Grid cell states
typedef enum {
    EMPTY,
    WALL,
    START,
    END
} CellState;

// Grid cell
typedef struct {
    CellState state;
    int distance;
    struct {
        int x;
        int y;
    } parent;
} Cell;

// Grid
typedef struct {
    Cell cells[ROWS][COLS];
    int start_x;
    int start_y;
    int end_x;
    int end_y;
} Grid;

// Initialize grid
void init_grid(Grid *grid) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid->cells[i][j].state = EMPTY;
            grid->cells[i][j].distance = -1;
            grid->cells[i][j].parent.x = -1;
            grid->cells[i][j].parent.y = -1;
        }
    }

    // Set start and end cells
    grid->start_x = 0;
    grid->start_y = 0;
    grid->end_x = ROWS - 1;
    grid->end_y = COLS - 1;

    // Set walls
    grid->cells[1][1].state = WALL;
    grid->cells[2][2].state = WALL;
    grid->cells[3][3].state = WALL;
}

// Print grid
void print_grid(const Grid *grid) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            switch (grid->cells[i][j].state) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case START:
                    printf("S");
                    break;
                case END:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

// Check if cell is valid
bool is_valid_cell(const Grid *grid, int x, int y) {
    return x >= 0 && x < ROWS && y >= 0 && y < COLS && grid->cells[x][y].state != WALL;
}

// Get neighbors of cell
void get_neighbors(const Grid *grid, int x, int y, int *neighbors) {
    int count = 0;

    if (is_valid_cell(grid, x - 1, y)) {
        neighbors[count++] = (x - 1) * COLS + y;
    }
    if (is_valid_cell(grid, x + 1, y)) {
        neighbors[count++] = (x + 1) * COLS + y;
    }
    if (is_valid_cell(grid, x, y - 1)) {
        neighbors[count++] = x * COLS + y - 1;
    }
    if (is_valid_cell(grid, x, y + 1)) {
        neighbors[count++] = x * COLS + y + 1;
    }
}

// Find path using BFS
bool find_path(Grid *grid) {
    // Queue of cells to visit
    int queue[ROWS * COLS];
    int front = 0;
    int rear = 0;

    // Mark start cell as visited
    grid->cells[grid->start_x][grid->start_y].distance = 0;
    queue[rear++] = grid->start_x * COLS + grid->start_y;

    // While there are cells to visit
    while (front < rear) {
        // Dequeue current cell
        int cell_index = queue[front++];

        // Get current cell's coordinates
        int x = cell_index / COLS;
        int y = cell_index % COLS;

        // Check if current cell is end cell
        if (x == grid->end_x && y == grid->end_y) {
            return true;
        }

        // Get neighbors of current cell
        int neighbors[4];
        get_neighbors(grid, x, y, neighbors);

        // For each neighbor
        for (int i = 0; i < 4; i++) {
            int neighbor_index = neighbors[i];

            // If neighbor is valid and not visited
            if (neighbor_index >= 0 && grid->cells[neighbor_index / COLS][neighbor_index % COLS].distance == -1) {
                // Mark neighbor as visited
                grid->cells[neighbor_index / COLS][neighbor_index % COLS].distance = grid->cells[x][y].distance + 1;

                // Set neighbor's parent to current cell
                grid->cells[neighbor_index / COLS][neighbor_index % COLS].parent.x = x;
                grid->cells[neighbor_index / COLS][neighbor_index % COLS].parent.y = y;

                // Enqueue neighbor
                queue[rear++] = neighbor_index;
            }
        }
    }

    // No path found
    return false;
}

// Print path
void print_path(const Grid *grid) {
    int x = grid->end_x;
    int y = grid->end_y;

    // While not at start cell
    while (x != grid->start_x || y != grid->start_y) {
        // Print cell
        printf("(%d, %d)\n", x, y);

        // Move to parent cell
        int parent_x = grid->cells[x][y].parent.x;
        int parent_y = grid->cells[x][y].parent.y;
        x = parent_x;
        y = parent_y;
    }

    // Print start cell
    printf("(%d, %d)\n", x, y);
}

int main() {
    // Create grid
    Grid grid;
    init_grid(&grid);

    // Find path
    bool path_found = find_path(&grid);

    // Print grid
    print_grid(&grid);

    // Print path
    if (path_found) {
        printf("Path found:\n");
        print_path(&grid);
    } else {
        printf("No path found.\n");
    }

    return 0;
}