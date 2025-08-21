//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10

// A utility structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    int f, g, h; // f = g + h
} Cell;

// A utility function to check whether a given cell (row, col)
// can be included in the path or not
bool is_valid(int row, int col, int grid[ROW][COL]) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (grid[row][col] == 0);
}

// A utility function to create a cell
Cell create_cell(int parent_i, int parent_j, int g, int h) {
    Cell cell;
    cell.parent_i = parent_i;
    cell.parent_j = parent_j;
    cell.g = g;
    cell.h = h;
    cell.f = g + h;
    return cell;
}

// A function to print the path from the start to the destination
void print_path(Cell cellDetails[ROW][COL], int row, int col) {
    int i = row;
    int j = col;
    printf("Path: ");
    while (!(cellDetails[i][j].parent_i == i && cellDetails[i][j].parent_j == j)) {
        printf("(%d,%d) <- ", i, j);
        int temp_i = cellDetails[i][j].parent_i;
        int temp_j = cellDetails[i][j].parent_j;
        i = temp_i;
        j = temp_j;
    }
    printf("(%d,%d)\n", i, j);
}

// The A* search algorithm
void a_star_search(int grid[ROW][COL], int start_row, int start_col, int dest_row, int dest_col) {
    if (is_valid(start_row, start_col, grid) == false ||
        is_valid(dest_row, dest_col, grid) == false) {
        printf("Invalid start or destination coordinates.\n");
        return;
    }

    // Create a closed list and initialize it to false
    bool closedList[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            closedList[i][j] = false;
        }
    }

    // Create a 2D array to hold the details of each cell
    Cell cellDetails[ROW][COL];

    // Initialize the cell details
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j] = create_cell(-1, -1, INT_MAX, INT_MAX);
        }
    }

    // Initialize the starting cell
    cellDetails[start_row][start_col] = create_cell(start_row, start_col, 0, 0);

    // Create an open list and add the starting cell to it
    bool openList[ROW][COL] = {0};
    openList[start_row][start_col] = true;

    // Loop until you find the destination or the open list is empty
    while (true) {
        int current_row = -1, current_col = -1;
        int min_f = INT_MAX;

        // Find the cell with the lowest f value
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (openList[i][j] && cellDetails[i][j].f < min_f) {
                    min_f = cellDetails[i][j].f;
                    current_row = i;
                    current_col = j;
                }
            }
        }

        // If we couldn't find a valid cell, exit
        if (current_row == -1) {
            printf("No path found.\n");
            return;
        }

        // If we reached the destination, print the path
        if (current_row == dest_row && current_col == dest_col) {
            print_path(cellDetails, current_row, current_col);
            return;
        }

        // Remove the current cell from the open list and add to closed list
        openList[current_row][current_col] = false;
        closedList[current_row][current_col] = true;

        // Check the neighbors of the current cell
        for (int row_offset = -1; row_offset <= 1; row_offset++) {
            for (int col_offset = -1; col_offset <= 1; col_offset++) {
                if (abs(row_offset) + abs(col_offset) != 1) continue; // Only consider horizontal/vertical neighbors

                int neighbor_row = current_row + row_offset;
                int neighbor_col = current_col + col_offset;

                if (is_valid(neighbor_row, neighbor_col, grid) && !closedList[neighbor_row][neighbor_col]) {
                    int g_new = cellDetails[current_row][current_col].g + 1; // Cost of 1 for moving to neighbor
                    int h_new = abs(neighbor_row - dest_row) + abs(neighbor_col - dest_col); // Manhattan heuristic

                    // If the new g value is better or the cell is not in the open list, update its details
                    if (g_new < cellDetails[neighbor_row][neighbor_col].g) {
                        cellDetails[neighbor_row][neighbor_col] = create_cell(current_row, current_col, g_new, h_new);
                        openList[neighbor_row][neighbor_col] = true;
                    }
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 1, 0, 1},
        {0, 1, 0, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
        {1, 1, 1, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
        {0, 1, 1, 1, 1, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 1},
        {0, 1, 1, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 1, 1, 0}
    };

    int start_row = 0, start_col = 0; // Starting cell
    int dest_row = 9, dest_col = 9; // Destination cell
    a_star_search(grid, start_row, start_col, dest_row, dest_col);
    return 0;
}