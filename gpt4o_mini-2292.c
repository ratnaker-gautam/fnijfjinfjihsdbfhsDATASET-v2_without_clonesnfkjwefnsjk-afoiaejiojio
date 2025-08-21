//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

#define INF 999999
#define HEURISTIC(x1, y1, x2, y2) (abs(x1 - x2) + abs(y1 - y2))

typedef struct {
    int parent_x, parent_y;
    int g_cost, h_cost, f_cost;
} Cell;

bool is_valid(int row, int col, int grid[ROW][COL]) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] != 1);
}

void initialize_cells(Cell cell[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cell[i][j].g_cost = INF;
            cell[i][j].h_cost = INF;
            cell[i][j].f_cost = INF;
            cell[i][j].parent_x = -1;
            cell[i][j].parent_y = -1;
        }
    }
}

void print_path(Cell cell[ROW][COL], int start_row, int start_col, int goal_row, int goal_col) {
    int path_row = goal_row, path_col = goal_col;
    while (!(path_row == start_row && path_col == start_col)) {
        printf("(%d, %d) <- ", path_row, path_col);
        int tmp_row = cell[path_row][path_col].parent_x;
        int tmp_col = cell[path_row][path_col].parent_y;
        path_row = tmp_row;
        path_col = tmp_col;
    }
    printf("(%d, %d)\n", start_row, start_col);
}

int a_star(int grid[ROW][COL], int start_row, int start_col, int goal_row, int goal_col) {
    Cell cell[ROW][COL];
    initialize_cells(cell);

    cell[start_row][start_col].g_cost = 0;
    cell[start_row][start_col].h_cost = HEURISTIC(start_row, start_col, goal_row, goal_col);
    cell[start_row][start_col].f_cost = cell[start_row][start_col].g_cost + cell[start_row][start_col].h_cost;

    bool visited[ROW][COL] = { false };
    
    int open_set[ROW * COL][2];
    int open_set_size = 0;
    open_set[open_set_size][0] = start_row; open_set[open_set_size][1] = start_col; 
    open_set_size++;

    while (open_set_size > 0) {
        int current_index = 0;
        for (int i = 1; i < open_set_size; i++) {
            int x = open_set[i][0];
            int y = open_set[i][1];
            if (cell[x][y].f_cost < cell[open_set[current_index][0]][open_set[current_index][1]].f_cost) {
                current_index = i;
            }
        }

        int current_row = open_set[current_index][0];
        int current_col = open_set[current_index][1];

        if (current_row == goal_row && current_col == goal_col) {
            print_path(cell, start_row, start_col, goal_row, goal_col);
            return 1; // Path found
        }

        open_set[current_index][0] = open_set[open_set_size - 1][0];
        open_set[current_index][1] = open_set[open_set_size - 1][1];
        open_set_size--;

        visited[current_row][current_col] = true;

        int row_moves[] = {-1, 1, 0, 0};
        int col_moves[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int new_row = current_row + row_moves[i];
            int new_col = current_col + col_moves[i];

            if (is_valid(new_row, new_col, grid) && !visited[new_row][new_col]) {
                int temp_g_cost = cell[current_row][current_col].g_cost + 1;
                
                if (temp_g_cost < cell[new_row][new_col].g_cost) {
                    cell[new_row][new_col].parent_x = current_row;
                    cell[new_row][new_col].parent_y = current_col;
                    cell[new_row][new_col].g_cost = temp_g_cost;
                    cell[new_row][new_col].h_cost = HEURISTIC(new_row, new_col, goal_row, goal_col);
                    cell[new_row][new_col].f_cost = cell[new_row][new_col].g_cost + cell[new_row][new_col].h_cost;

                    bool found = false;
                    for (int j = 0; j < open_set_size; j++) {
                        if (open_set[j][0] == new_row && open_set[j][1] == new_col) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        open_set[open_set_size][0] = new_row;
                        open_set[open_set_size][1] = new_col;
                        open_set_size++;
                    }
                }
            }
        }
    }
    return 0; // Path not found
}

int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 1, 1, 0, 0, 0, 0, 0},
    };

    int start_row = 0, start_col = 0;
    int goal_row = 9, goal_col = 9;

    if (!a_star(grid, start_row, start_col, goal_row, goal_col)) {
        printf("Path not found!\n");
    }

    return 0;
}