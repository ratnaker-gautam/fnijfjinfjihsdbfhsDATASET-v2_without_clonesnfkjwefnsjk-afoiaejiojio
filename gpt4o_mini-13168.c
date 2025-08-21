//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

// Function to check if a given cell is valid
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// Function to check if the cell is blocked
bool isBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 1;
}

// Function to check if the destination is reached
bool isDestination(int row, int col, int dest_row, int dest_col) {
    return (row == dest_row) && (col == dest_col);
}

// Heuristic function: Euclidean distance
double calculateH(int row, int col, int dest_row, int dest_col) {
    return ((double)sqrt((row - dest_row) * (row - dest_row) +
                         (col - dest_col) * (col - dest_col)));
}

// Function to print the path
void tracePath(Node nodes[ROW][COL], int dest_row, int dest_col) {
    printf("The path from source to destination is: \n");
    int row = dest_row;
    int col = dest_col;

    while (!(nodes[row][col].parent_i == row && nodes[row][col].parent_j == col)) {
        printf("(%d, %d) <- ", row, col);
        int temp_row = nodes[row][col].parent_i;
        int temp_col = nodes[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("(%d, %d)\n", row, col);
}

// A* Pathfinding algorithm
void aStar(int grid[ROW][COL], int src_row, int src_col, int dest_row, int dest_col) {
    // If the source is out of bounds or blocked
    if (!isValid(src_row, src_col) || !isValid(dest_row, dest_col) ||
        isBlocked(grid, src_row, src_col) || isBlocked(grid, dest_row, dest_col)) {
        printf("Invalid source or destination.\n");
        return;
    }

    bool closedList[ROW][COL] = { false };
    Node nodes[ROW][COL];

    // Initialize the cost and parent variables
    for (int r = 0; r < ROW; r++) {
        for (int c = 0; c < COL; c++) {
            nodes[r][c].f = nodes[r][c].g = nodes[r][c].h = INT_MAX;
            nodes[r][c].parent_i = -1;
            nodes[r][c].parent_j = -1;
        }
    }

    nodes[src_row][src_col].g = 0.0;
    nodes[src_row][src_col].h = calculateH(src_row, src_col, dest_row, dest_col);
    nodes[src_row][src_col].f = nodes[src_row][src_col].g + nodes[src_row][src_col].h;

    // Create open list
    bool openList[ROW][COL] = { false };
    openList[src_row][src_col] = true;

    while (true) {
        // Find the cell with the lowest f value
        double min_f = INT_MAX;
        int min_f_row = -1, min_f_col = -1;
        for (int r = 0; r < ROW; r++) {
            for (int c = 0; c < COL; c++) {
                if (openList[r][c] && (nodes[r][c].f < min_f)) {
                    min_f = nodes[r][c].f;
                    min_f_row = r;
                    min_f_col = c;
                }
            }
        }

        // If no cell was found, the destination is unreachable
        if (min_f_row == -1) {
            printf("Destination unreachable.\n");
            return;
        }

        // Current cell
        int current_row = min_f_row;
        int current_col = min_f_col;

        // If we reached the destination
        if (isDestination(current_row, current_col, dest_row, dest_col)) {
            tracePath(nodes, dest_row, dest_col);
            return;
        }

        // Current cell is now closed
        openList[current_row][current_col] = false;
        closedList[current_row][current_col] = true;

        // Iterate through adjacent cells
        for (int r_offset = -1; r_offset <= 1; r_offset++) {
            for (int c_offset = -1; c_offset <= 1; c_offset++) {
                if ((r_offset == 0 && c_offset == 0) || (abs(r_offset) == abs(c_offset))) {
                    // Skip the current cell and diagonal moves
                    continue;
                }

                int adj_row = current_row + r_offset;
                int adj_col = current_col + c_offset;

                if (isValid(adj_row, adj_col) && !isBlocked(grid, adj_row, adj_col) &&
                    !closedList[adj_row][adj_col]) {
                    
                    double tentative_g = nodes[current_row][current_col].g + 1.0;

                    // If node is not in open list or we found a better path
                    if (!openList[adj_row][adj_col] || tentative_g < nodes[adj_row][adj_col].g) {
                        nodes[adj_row][adj_col].g = tentative_g;
                        nodes[adj_row][adj_col].h = calculateH(adj_row, adj_col, dest_row, dest_col);
                        nodes[adj_row][adj_col].f = nodes[adj_row][adj_col].g + nodes[adj_row][adj_col].h;

                        nodes[adj_row][adj_col].parent_i = current_row;
                        nodes[adj_row][adj_col].parent_j = current_col;

                        openList[adj_row][adj_col] = true;
                    }
                }
            }
        }
    }
}

// Main function
int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 1, 1, 1, 1, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 1, 1, 1, 0},
        {0, 1, 1, 1, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 1, 0, 1},
        {1, 1, 1, 1, 0, 0, 0, 0, 0, 1},
        {0, 0, 0, 1, 1, 1, 1, 1, 0, 0},
        {0, 1, 0, 0, 0, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0}
    };

    int src_row = 0, src_col = 0; // Starting point
    int dest_row = 8, dest_col = 9; // Destination point

    aStar(grid, src_row, src_col, dest_row, dest_col);

    return 0;
}