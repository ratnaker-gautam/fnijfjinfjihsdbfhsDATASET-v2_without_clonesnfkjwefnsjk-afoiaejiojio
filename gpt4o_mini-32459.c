//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 5
#define COL 5

// Structure to represent a cell in the grid
typedef struct {
    int x;
    int y;
} Cell;

// Function to check if a cell is valid
bool is_valid(int row, int col, int grid[ROW][COL]) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (grid[row][col] == 1);
}

// Function to find the shortest path using Breadth-First Search (BFS)
void bfs(int grid[ROW][COL], Cell start, Cell goal) {
    int row_directions[] = {-1, 1, 0, 0}; // Up, Down, Left, Right
    int col_directions[] = {0, 0, -1, 1};

    bool visited[ROW][COL] = {false};
    visited[start.x][start.y] = true;

    Cell queue[ROW * COL];
    int front = -1, rear = -1;

    // Enqueue the starting cell
    queue[++rear] = start;
    front++;

    // Array to store the parent of each cell for path reconstruction
    Cell parent[ROW][COL];

    while (front <= rear) {
        Cell current = queue[front++];
        
        // Check if we've reached the goal
        if (current.x == goal.x && current.y == goal.y) {
            printf("Path Found:\n");
            Cell step = current;
            while (!(step.x == start.x && step.y == start.y)) {
                printf("(%d, %d) <- ", step.x, step.y);
                step = parent[step.x][step.y];
            }
            printf("(%d, %d)\n", start.x, start.y);
            return;
        }

        // Explore all 4 possible directions
        for (int i = 0; i < 4; i++) {
            int new_row = current.x + row_directions[i];
            int new_col = current.y + col_directions[i];

            if (is_valid(new_row, new_col, grid) && !visited[new_row][new_col]) {
                visited[new_row][new_col] = true;
                parent[new_row][new_col] = current; // Set parent for path reconstruction
                queue[++rear] = (Cell){new_row, new_col}; // Enqueue the new cell
            }
        }
    }
    printf("No Path Found.\n");
}

// Utility function to print the grid
void print_grid(int grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int grid[ROW][COL] = {
        {1, 0, 1, 1, 1},
        {1, 0, 1, 0, 1},
        {1, 1, 1, 0, 1},
        {0, 0, 0, 1, 1},
        {1, 1, 1, 0, 1}
    };

    Cell start = {0, 0}; // Start position
    Cell goal = {4, 4};  // Goal position

    printf("Grid:\n");
    print_grid(grid);

    bfs(grid, start, goal);
    
    return 0;
}