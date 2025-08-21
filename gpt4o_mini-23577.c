//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

// Node structure for storing information about each grid cell
typedef struct Node {
    int parent_i, parent_j;
    double f, g, h;
} Node;

// Create a grid and an array of nodes
int grid[ROW][COL] = {
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 1, 1, 1, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 1, 1, 0},
    {0, 1, 1, 1, 0, 0, 0, 0, 1, 0},
    {0, 0, 0, 1, 0, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

Node nodes[ROW][COL];

bool is_valid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0);
}

double heuristic(int row, int col, int target_row, int target_col) {
    return abs(row - target_row) + abs(col - target_col);
}

// A* pathfinding algorithm
void a_star(int start_row, int start_col, int target_row, int target_col) {
    // Directions for moving in the grid
    int row_direction[] = {-1, 1, 0, 0};
    int col_direction[] = {0, 0, -1, 1};

    bool closed_list[ROW][COL] = {false};
    int open_list[ROW * COL][2];  // Holds the list of cells to be evaluated
    int open_list_size = 0;

    // Initialize the starting node
    nodes[start_row][start_col].g = 0;
    nodes[start_row][start_col].h = heuristic(start_row, start_col, target_row, target_col);
    nodes[start_row][start_col].f = nodes[start_row][start_col].g + nodes[start_row][start_col].h;
    nodes[start_row][start_col].parent_i = start_row;
    nodes[start_row][start_col].parent_j = start_col;

    // Add starting node to open list
    open_list[open_list_size][0] = start_row;
    open_list[open_list_size][1] = start_col;
    open_list_size++;

    while (open_list_size > 0) {
        // Find node with the lowest f value
        int lowest_f_index = 0;
        for (int i = 1; i < open_list_size; i++) {
            if (nodes[open_list[i][0]][open_list[i][1]].f < nodes[open_list[lowest_f_index][0]][open_list[lowest_f_index][1]].f) {
                lowest_f_index = i;
            }
        }

        // Get the node with the lowest f value
        int current_row = open_list[lowest_f_index][0];
        int current_col = open_list[lowest_f_index][1];

        // Remove the node from the open list
        for (int i = lowest_f_index; i < open_list_size - 1; i++) {
            open_list[i][0] = open_list[i + 1][0];
            open_list[i][1] = open_list[i + 1][1];
        }
        open_list_size--;

        // Mark the node as processed
        closed_list[current_row][current_col] = true;

        // Check if we reached the target
        if (current_row == target_row && current_col == target_col) {
            // Target found; reconstruct the path
            printf("Path found:\n");
            int path_row = current_row, path_col = current_col;
            while (!(path_row == start_row && path_col == start_col)) {
                printf("(%d, %d) ", path_row, path_col);
                int temp_row = nodes[path_row][path_col].parent_i;
                int temp_col = nodes[path_row][path_col].parent_j;
                path_row = temp_row; path_col = temp_col;
            }
            printf("(%d, %d)\n", start_row, start_col);
            return;
        }

        // Explore neighbors
        for (int i = 0; i < 4; i++) {
            int neighbor_row = current_row + row_direction[i];
            int neighbor_col = current_col + col_direction[i];

            if (is_valid(neighbor_row, neighbor_col) && !closed_list[neighbor_row][neighbor_col]) {
                double g_new = nodes[current_row][current_col].g + 1;
                if (g_new < nodes[neighbor_row][neighbor_col].g || !(nodes[neighbor_row][neighbor_col].f)) {
                    // Update the node
                    nodes[neighbor_row][neighbor_col].g = g_new;
                    nodes[neighbor_row][neighbor_col].h = heuristic(neighbor_row, neighbor_col, target_row, target_col);
                    nodes[neighbor_row][neighbor_col].f = nodes[neighbor_row][neighbor_col].g + nodes[neighbor_row][neighbor_col].h;
                    nodes[neighbor_row][neighbor_col].parent_i = current_row;
                    nodes[neighbor_row][neighbor_col].parent_j = current_col;

                    // If the node is not in the open list, add it
                    bool found_in_open_list = false;
                    for (int j = 0; j < open_list_size; j++) {
                        if (open_list[j][0] == neighbor_row && open_list[j][1] == neighbor_col) {
                            found_in_open_list = true;
                            break;
                        }
                    }
                    if (!found_in_open_list) {
                        open_list[open_list_size][0] = neighbor_row;
                        open_list[open_list_size][1] = neighbor_col;
                        open_list_size++;
                    }
                }
            }
        }
    }

    printf("Path not found.\n");
}

int main() {
    int start_row = 0, start_col = 0; // starting position
    int target_row = 9, target_col = 9; // target position

    // Initialize the nodes
    for (int row = 0; row < ROW; row++) {
        for (int col = 0; col < COL; col++) {
            nodes[row][col].g = INFINITY; // No cost to reach at start
            nodes[row][col].h = 0;
            nodes[row][col].f = 0;
            nodes[row][col].parent_i = -1;
            nodes[row][col].parent_j = -1;
        }
    }

    a_star(start_row, start_col, target_row, target_col);
    return 0;
}