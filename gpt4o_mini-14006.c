//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// Define the structure of a cell in the grid
typedef struct {
    int parent_i, parent_j; // Coordinates of the parent cell
    double f, g, h;         // Cost values
} Cell;

// Function prototypes
bool isSafe(int row, int col, int grid[ROW][COL]);
void aStarSearch(int grid[ROW][COL], int start_row, int start_col, int end_row, int end_col);
double calculateHValue(int row, int col, int dest_row, int dest_col);
void printPath(Cell cellDetails[ROW][COL], int dest_row, int dest_col);

int main() {
    // A 9x10 grid with obstacles
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Starting and ending coordinates
    int start_row = 0, start_col = 0;
    int end_row = 8, end_col = 9;

    aStarSearch(grid, start_row, start_col, end_row, end_col);

    return 0;
}

// Function to check if a cell is safe for the path
bool isSafe(int row, int col, int grid[ROW][COL]) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0);
}

// Function to implement A* algorithm
void aStarSearch(int grid[ROW][COL], int start_row, int start_col, int end_row, int end_col) {
    // Checking if the start or end position is blocked
    if (!isSafe(start_row, start_col, grid) || !isSafe(end_row, end_col, grid)) {
        printf("Start or End position is blocked!\n");
        return;
    }

    // Create a closed list and an open list
    bool closedList[ROW][COL] = {false};
    Cell cellDetails[ROW][COL]; // Store details of each cell

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = 0.0;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    // Initialize starting position
    int i = start_row, j = start_col;
    cellDetails[i][j].g = 0.0;
    cellDetails[i][j].h = 0.0;
    cellDetails[i][j].f = 0.0;
    cellDetails[i][j].parent_i = i;
    cellDetails[i][j].parent_j = j;

    // Create an open list to hold cells to be evaluated
    bool openList[ROW][COL] = {false};
    openList[i][j] = true;

    while (true) {
        // Find the cell with the lowest f value
        double minF = 1e9;
        int min_i = -1, min_j = -1;

        for (int row = 0; row < ROW; row++) {
            for (int col = 0; col < COL; col++) {
                if (openList[row][col] && (cellDetails[row][col].f < minF)) {
                    minF = cellDetails[row][col].f;
                    min_i = row;
                    min_j = col;
                }
            }
        }

        // If there are no items left in the open list, exit
        if (min_i == -1 && min_j == -1) {
            printf("Path not found!\n");
            return;
        }

        // If we have reached the destination
        if (min_i == end_row && min_j == end_col) {
            printPath(cellDetails, end_row, end_col);
            return;
        }

        // Remove the cell from the open list and add it to the closed list
        openList[min_i][min_j] = false;
        closedList[min_i][min_j] = true;

        // Loop through all possible movements
        for (int new_i = min_i - 1; new_i <= min_i + 1; new_i++) {
            for (int new_j = min_j - 1; new_j <= min_j + 1; new_j++) {
                // Check if this position is valid
                if (isSafe(new_i, new_j, grid) && !closedList[new_i][new_j]) {
                    // Calculate the new g, h, f values
                    double g_new = cellDetails[min_i][min_j].g + ((new_i - min_i == 0 || new_j - min_j == 0) ? 1.0 : 1.414);
                    double h_new = calculateHValue(new_i, new_j, end_row, end_col);
                    double f_new = g_new + h_new;

                    // If the cell is not in the open list or if it has a better f value
                    if (!openList[new_i][new_j] || cellDetails[new_i][new_j].f > f_new) {
                        cellDetails[new_i][new_j].g = g_new;
                        cellDetails[new_i][new_j].h = h_new;
                        cellDetails[new_i][new_j].f = f_new;
                        cellDetails[new_i][new_j].parent_i = min_i;
                        cellDetails[new_i][new_j].parent_j = min_j;

                        openList[new_i][new_j] = true;
                    }
                }
            }
        }
    }
}

// Function to calculate heuristic value (H)
double calculateHValue(int row, int col, int dest_row, int dest_col) {
    return ((double)(row - dest_row) * (row - dest_row) + (double)(col - dest_col) * (col - dest_col));
}

// Function to print the path from the end cell to the start cell
void printPath(Cell cellDetails[ROW][COL], int dest_row, int dest_col) {
    printf("The path is: \n");
    int row = dest_row;
    int col = dest_col;

    while (cellDetails[row][col].parent_i != row || cellDetails[row][col].parent_j != col) {
        printf("-> (%d, %d) ", row, col);
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("-> (%d, %d)", row, col);
    printf("\n");
}