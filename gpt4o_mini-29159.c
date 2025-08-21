//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define GRID_SIZE 10
#define INFINITY 9999

typedef struct {
    int row, col;
} Point;

typedef struct {
    Point point;
    int cost;
} Node;

// Create a graph as a 2D array
int grid[GRID_SIZE][GRID_SIZE] = {
    {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 1, 1, 0, 1, 0},
    {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 1, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 1, 1, 1, 1, 1, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

bool visited[GRID_SIZE][GRID_SIZE];
Node path[GRID_SIZE * GRID_SIZE];

int directions[4][2] = {
    {1, 0}, // Down
    {0, 1}, // Right
    {-1, 0}, // Up
    {0, -1}  // Left
};

// Function to check whether a point is valid and not blocked
bool is_valid(Point p) {
    return (p.row >= 0 && p.row < GRID_SIZE &&
            p.col >= 0 && p.col < GRID_SIZE &&
            grid[p.row][p.col] == 0 && !visited[p.row][p.col]);
}

// Heuristic function for A*
int heuristic(Point start, Point end) {
    return abs(start.row - end.row) + abs(start.col - end.col);
}

// A* Pathfinding Algorithm
void a_star(Point start, Point goal) {
    int index = 0;
    Node open_list[GRID_SIZE * GRID_SIZE];
    memset(visited, false, sizeof(visited));

    open_list[index++] = (Node) {start, heuristic(start, goal)};
    visited[start.row][start.col] = true;

    while (index > 0) {
        // Find the node with the lowest cost
        int min_cost_index = 0;
        for (int i = 1; i < index; i++) {
            if (open_list[i].cost < open_list[min_cost_index].cost) {
                min_cost_index = i;
            }
        }
        
        Node current = open_list[min_cost_index];
        if (current.point.row == goal.row && current.point.col == goal.col) {
            // Path found!
            printf("Path from (%d, %d) to (%d, %d):\n", start.row, start.col, goal.row, goal.col);
            printf("Coordinates: \n");
            for (int j = 0; j < index; j++) {
                printf("(%d, %d) ", path[j].point.row, path[j].point.col);
            }
            return;
        }

        // Move to the next node
        for (int i = 0; i < 4; i++) {
            Point neighbor = {current.point.row + directions[i][0], current.point.col + directions[i][1]};
            if (is_valid(neighbor)) {
                visited[neighbor.row][neighbor.col] = true;
                path[index++] = (Node) {neighbor, index + heuristic(neighbor, goal)};
                open_list[index - 1] = path[index - 1];
            }
        }
        // Remove the processed node
        open_list[min_cost_index] = open_list[index - 1];
        index--;
    }
    printf("No path found from (%d, %d) to (%d, %d)\n", start.row, start.col, goal.row, goal.col);
}

int main() {
    Point start = {0, 0};
    Point goal = {9, 9};

    a_star(start, goal);
    return 0;
}