//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 5
#define COL 5

typedef struct {
    int parent_i, parent_j;
    int f, g, h;
} Cell;

typedef struct {
    int x, y;
} Point;

Point create_point(int x, int y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

bool is_safe(int row, int col, int grid[ROW][COL]) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (grid[row][col] == 1);
}

void print_path(Cell cellDetails[ROW][COL], Point dest) {
    printf("Sherlock shows the path of deduction:\n");
    int row = dest.x;
    int col = dest.y;

    while (!(cellDetails[row][col].parent_i == row && cellDetails[row][col].parent_j == col)) {
        printf(" -> (%d, %d)", row, col);
        int temp_row = cellDetails[row][col].parent_i;
        col = cellDetails[row][col].parent_j;
        row = temp_row;
    }
    printf(" -> (%d, %d) [Start]\n", row, col);
}

int calculate_h(int row, int col, Point dest) {
    return abs(row - dest.x) + abs(col - dest.y); // Manhattan distance
}

void a_star_search(int grid[ROW][COL], Point start, Point dest) {
    if (is_safe(start.x, start.y, grid) == false ||
        is_safe(dest.x, dest.y, grid) == false) {
        printf("Either the start or destination point is invalid!\n");
        return;
    }

    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    Cell cellDetails[ROW][COL];
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            cellDetails[i][j] = (Cell){-1, -1, INT_MAX, INT_MAX, INT_MAX};

    int i, j;
    i = start.x, j = start.y;
    cellDetails[i][j].f = 0;
    cellDetails[i][j].g = 0;
    cellDetails[i][j].h = 0;
    cellDetails[i][j].parent_i = i;
    cellDetails[i][j].parent_j = j;

    bool foundDest = false;

    while (1) {
        int min_f = INT_MAX;
        int min_i = -1, min_j = -1;

        for (i = 0; i < ROW; i++) {
            for (j = 0; j < COL; j++) {
                if (closedList[i][j] == false && cellDetails[i][j].f < min_f) {
                    min_f = cellDetails[i][j].f;
                    min_i = i;
                    min_j = j;
                }
            }
        }

        if (min_i == -1 || min_j == -1) {
            printf("No path found!\n");
            return;
        }

        i = min_i;
        j = min_j;
        closedList[i][j] = true;

        if (i == dest.x && j == dest.y) {
            foundDest = true;
            break;
        }

        // Iterate all 4 possible moves (up, down, left, right)
        for (int new_i = i - 1; new_i <= i + 1; new_i++) {
            for (int new_j = j - 1; new_j <= j + 1; new_j++) {
                if (is_safe(new_i, new_j, grid) && (new_i != i || new_j != j)) {
                    int g_new = cellDetails[i][j].g + 1;
                    int h_new = calculate_h(new_i, new_j, dest);
                    int f_new = g_new + h_new;

                    if (cellDetails[new_i][new_j].f == INT_MAX || cellDetails[new_i][new_j].f > f_new) {
                        cellDetails[new_i][new_j].f = f_new;
                        cellDetails[new_i][new_j].g = g_new;
                        cellDetails[new_i][new_j].h = h_new;
                        cellDetails[new_i][new_j].parent_i = i;
                        cellDetails[new_i][new_j].parent_j = j;
                    }
                }
            }
        }
    }
    
    print_path(cellDetails, dest);
}

int main() {
    int grid[ROW][COL] =
        { {1, 1, 1, 0, 1},
          {0, 1, 0, 1, 1},
          {1, 1, 1, 0, 1},
          {1, 0, 1, 1, 1},
          {1, 1, 1, 0, 1} };
          
    Point start = create_point(0, 0);
    Point dest = create_point(4, 4);

    printf("Elementary, my dear Watson! Let's find the path...\n");
    a_star_search(grid, start, dest);

    return 0;
}