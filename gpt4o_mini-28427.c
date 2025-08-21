//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10
#define INF 99999

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node parent;
    double f, g, h;
    bool valid;
} Cell;

Cell grid[ROW][COL];

void init_grid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].f = INF;
            grid[i][j].g = INF;
            grid[i][j].h = INF;
            grid[i][j].valid = true; // Assume all cells are walkable
        }
    }
}

// Heuristic function (using Manhattan distance)
double heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void print_path(Node path[], int length) {
    printf("Path found: ");
    for (int i = 0; i < length; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

bool a_star(Node start, Node goal) {
    Node openList[ROW * COL];
    int openListCount = 0;
    
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].h = heuristic(start, goal);
    grid[start.x][start.y].f = grid[start.x][start.y].g + grid[start.x][start.y].h;

    openList[openListCount++] = start;

    while (openListCount > 0) {
        // Sort openList based on f value
        for (int i = 0; i < openListCount - 1; i++) {
            for (int j = 0; j < openListCount - i - 1; j++) {
                if (grid[openList[j].x][openList[j].y].f > grid[openList[j + 1].x][openList[j + 1].y].f) {
                    Node temp = openList[j];
                    openList[j] = openList[j + 1];
                    openList[j + 1] = temp;
                }
            }
        }

        // Take the first node from the list
        Node current = openList[0];
        if (current.x == goal.x && current.y == goal.y) {
            // Goal reached, build path back
            Node path[ROW * COL];
            int path_length = 0;

            while (!(current.x == start.x && current.y == start.y)) {
                path[path_length++] = current;
                current = grid[current.x][current.y].parent;
            }
            path[path_length++] = start;

            print_path(path, path_length);
            return true;
        }
        
        // Remove current from openList
        for (int i = 1; i < openListCount; i++) {
            openList[i - 1] = openList[i];
        }
        openListCount--;

        // Explore neighbors
        int neighbourOffsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int i = 0; i < 4; i++) {
            Node neighbour;
            neighbour.x = current.x + neighbourOffsets[i][0];
            neighbour.y = current.y + neighbourOffsets[i][1];

            // Check bounds and whether the cell is valid
            if (neighbour.x >= 0 && neighbour.x < ROW && neighbour.y >= 0 && neighbour.y < COL && grid[neighbour.x][neighbour.y].valid) {
                double g_new = grid[current.x][current.y].g + 1; // Assume uniform cost
                if (g_new < grid[neighbour.x][neighbour.y].g) {
                    grid[neighbour.x][neighbour.y].g = g_new;
                    grid[neighbour.x][neighbour.y].h = heuristic(neighbour, goal);
                    grid[neighbour.x][neighbour.y].f = grid[neighbour.x][neighbour.y].g + grid[neighbour.x][neighbour.y].h;
                    grid[neighbour.x][neighbour.y].parent = current;
                    
                    // Add neighbour to openList if not already there
                    bool inList = false;
                    for (int k = 0; k < openListCount; k++) {
                        if (openList[k].x == neighbour.x && openList[k].y == neighbour.y) {
                            inList = true;
                            break;
                        }
                    }
                    if (!inList) {
                        openList[openListCount++] = neighbour;
                    }
                }
            }
        }
    }

    printf("No path found!\n");
    return false;
}

int main() {
    init_grid();
    
    // Set some cells as blocked (not walkable)
    grid[3][1].valid = false;
    grid[3][2].valid = false;
    grid[3][3].valid = false;
    grid[4][3].valid = false;
    grid[5][3].valid = false;

    Node start = {0, 0}; // Starting position
    Node goal = {7, 8};  // Goal position

    printf("Starting A* Pathfinding from (%d, %d) to (%d, %d)!\n", start.x, start.y, goal.x, goal.y);
    a_star(start, goal);
    
    return 0;
}