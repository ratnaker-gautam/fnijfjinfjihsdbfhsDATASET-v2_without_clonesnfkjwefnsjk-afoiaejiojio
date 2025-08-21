//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Structure to hold a cell's data
typedef struct {
    int parent_i, parent_j; // Cell's parent coordinates
    double f, g, h;         // f = g + h, where g = cost from start, h = heuristic
} Cell;

// Function to find the minimum f cost cell
Cell findMinFCostCell(Cell cells[ROW][COL], bool closedList[ROW][COL]) {
    double min = INT_MAX;
    Cell minCell = {-1, -1, -1, -1, -1};

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (!closedList[i][j] && cells[i][j].f < min) {
                min = cells[i][j].f;
                minCell = cells[i][j];
                minCell.parent_i = i;
                minCell.parent_j = j;
            }
        }
    }
    return minCell;
}

// Heuristic function - here we use Manhattan distance
double calculateH(int row, int col, int dest_row, int dest_col) {
    return (double)(abs(row - dest_row) + abs(col - dest_col));
}

// A* algorithm for Pathfinding
void aStar(int maze[ROW][COL], int start[2], int dest[2]) {
    if (maze[start[0]][start[1]] == 1 || maze[dest[0]][dest[1]] == 1) {
        printf("Start or Destination is blocked.\n");
        return;
    }

    bool closedList[ROW][COL] = {false};
    Cell cells[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cells[i][j].f = INT_MAX;
            cells[i][j].g = INT_MAX;
            cells[i][j].h = INT_MAX;
            cells[i][j].parent_i = -1;
            cells[i][j].parent_j = -1;
        }
    }

    int i = start[0], j = start[1];
    cells[i][j].g = 0.0;
    cells[i][j].h = calculateH(i, j, dest[0], dest[1]);
    cells[i][j].f = cells[i][j].g + cells[i][j].h;
    
    int direction[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} }; // 4 directions (right, down, left, up)

    while (true) {
        Cell current = findMinFCostCell(cells, closedList);

        if (current.parent_i == -1) {
            printf("No valid path found.\n");
            return;
        }

        i = current.parent_i;
        j = current.parent_j;
        
        closedList[i][j] = true;
        
        if (i == dest[0] && j == dest[1]) {
            printf("Path found:\n");
            Cell pathCell = current;
            while (pathCell.parent_i != -1 && pathCell.parent_j != -1) {
                printf("(%d, %d) <- ", pathCell.parent_i, pathCell.parent_j); // Display path
                pathCell = cells[pathCell.parent_i][pathCell.parent_j];
            }
            printf("(%d, %d)\n", start[0], start[1]); // Start point
            return;
        }

        for (int k = 0; k < 4; k++) {
            int newRow = i + direction[k][0];
            int newCol = j + direction[k][1];
            if (newRow >= 0 && newRow < ROW && newCol >= 0 && newCol < COL && maze[newRow][newCol] == 0 && !closedList[newRow][newCol]) {
                
                double gNew = cells[i][j].g + 1;
                double hNew = calculateH(newRow, newCol, dest[0], dest[1]);
                double fNew = gNew + hNew;

                if (cells[newRow][newCol].f == INT_MAX || cells[newRow][newCol].f > fNew) {
                    cells[newRow][newCol].g = gNew;
                    cells[newRow][newCol].h = hNew;
                    cells[newRow][newCol].f = fNew;
                    cells[newRow][newCol].parent_i = i;
                    cells[newRow][newCol].parent_j = j;
                }
            }
        }
    }
}

int main() {
    int maze[ROW][COL] = {
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 1, 1, 1},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 1, 1, 0}
    };

    int start[2] = {0, 0}; // Starting point
    int dest[2] = {8, 9};  // Destination point
    aStar(maze, start, dest);

    return 0;
}