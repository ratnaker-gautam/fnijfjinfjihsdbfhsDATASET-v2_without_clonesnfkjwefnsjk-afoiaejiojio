//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define ROW 10
#define COL 10
#define INF 99999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;  // Parent node in the path
    double g;      // Cost from start to the current node
    double h;      // Heuristic cost from current node to end
    double f;      // Total cost
} Node;

// Function to calculate the heuristic distance (Euclidean)
double heuristic(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to check if a point is valid for movement
bool is_valid(int grid[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && grid[x][y] == 0);
}

// Function to get the index of a node in the closed list
int get_closed_index(Point *closed_list, int size, Point p) {
    for (int i = 0; i < size; i++) {
        if (closed_list[i].x == p.x && closed_list[i].y == p.y) {
            return i;
        }
    }
    return -1;
}

// A* Pathfinding Algorithm
void astar(int grid[ROW][COL], Point start, Point goal) {
    Node nodes[ROW][COL];
    Point open_list[ROW * COL];
    Point closed_list[ROW * COL];
    int open_count = 0, closed_count = 0;

    // Initialize nodes
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodes[i][j].g = INF;
            nodes[i][j].h = INF;
            nodes[i][j].f = INF;
            nodes[i][j].parent.x = -1; // No parent
            nodes[i][j].parent.y = -1;
        }
    }

    // Starting node
    nodes[start.x][start.y].g = 0;
    nodes[start.x][start.y].h = heuristic(start, goal);
    nodes[start.x][start.y].f = nodes[start.x][start.y].h;

    open_list[open_count++] = start;

    while (open_count > 0) {
        // Get the node with the lowest f in the open list
        int lowest_index = 0;
        for (int i = 1; i < open_count; i++) {
            if (nodes[open_list[i].x][open_list[i].y].f < nodes[open_list[lowest_index].x][open_list[lowest_index].y].f) {
                lowest_index = i;
            }
        }

        Point current = open_list[lowest_index];

        // Check if we've reached the goal
        if (current.x == goal.x && current.y == goal.y) {
            printf("Path found:\n");
            Point path[ROW * COL];
            int index = 0;

            // Backtrack to get the path
            while (current.x != -1 && current.y != -1) {
                path[index++] = current;
                current = nodes[current.x][current.y].parent;
            }

            // Print path in reverse order
            for (int i = index - 1; i >= 0; i--) {
                printf("(%d, %d) ", path[i].x, path[i].y);
            }
            printf("\n");
            return;
        }

        // Move current node from open to closed
        closed_list[closed_count++] = current;
        open_list[lowest_index] = open_list[--open_count]; // Remove current from open list

        // Explore neighbors (up, down, left, right)
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            Point neighbor = {current.x + dx[i], current.y + dy[i]};

            if (is_valid(grid, neighbor.x, neighbor.y)) {
                double new_g = nodes[current.x][current.y].g + 1; // Cost from current to neighbor

                // If neighbor is in closed list and does not provide a better path, skip
                if (get_closed_index(closed_list, closed_count, neighbor) != -1) {
                    continue;
                }

                if (new_g < nodes[neighbor.x][neighbor.y].g) {
                    nodes[neighbor.x][neighbor.y].g = new_g;
                    nodes[neighbor.x][neighbor.y].h = heuristic(neighbor, goal);
                    nodes[neighbor.x][neighbor.y].f = nodes[neighbor.x][neighbor.y].g + nodes[neighbor.x][neighbor.y].h;

                    // Update parent
                    nodes[neighbor.x][neighbor.y].parent = current;

                    // If neighbor is not in open list, add it
                    bool in_open = false;
                    for (int j = 0; j < open_count; j++) {
                        if (open_list[j].x == neighbor.x && open_list[j].y == neighbor.y) {
                            in_open = true;
                            break;
                        }
                    }

                    if (!in_open) {
                        open_list[open_count++] = neighbor;
                    }
                }
            }
        }
    }

    printf("No path found\n");
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 1, 0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 1, 1, 1, 0},
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 0},
        {0, 1, 1, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 0}
    };

    Point start = {0, 0}; // Starting point
    Point goal = {9, 9};  // Goal point

    astar(grid, start, goal);

    return 0;
}