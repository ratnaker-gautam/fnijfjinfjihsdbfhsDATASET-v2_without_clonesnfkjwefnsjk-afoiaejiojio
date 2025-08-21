//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_X 100
#define MAX_Y 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point point;
    int g_score;
    int h_score;
    int f_score;
} Node;

int main() {
    // Initialize the grid
    int grid[MAX_X][MAX_Y];
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            grid[i][j] = 0;
        }
    }

    // Set obstacles
    grid[10][10] = 1;
    grid[11][10] = 1;
    grid[12][10] = 1;

    // Initialize the start and goal points
    Point start = {0, 0};
    Point goal = {MAX_X - 1, MAX_Y - 1};

    // Initialize the open and closed sets
    Node** open_set = malloc(sizeof(Node*) * MAX_X * MAX_Y);
    Node** closed_set = malloc(sizeof(Node*) * MAX_X * MAX_Y);
    for (int i = 0; i < MAX_X * MAX_Y; i++) {
        open_set[i] = NULL;
        closed_set[i] = NULL;
    }

    // Add the start point to the open set
    Node* start_node = malloc(sizeof(Node));
    start_node->point = start;
    start_node->g_score = 0;
    start_node->h_score = abs(goal.x - start.x) + abs(goal.y - start.y);
    start_node->f_score = start_node->g_score + start_node->h_score;
    open_set[start.x + start.y * MAX_X] = start_node;

    // While the open set is not empty
    while (open_set[goal.x + goal.y * MAX_X] == NULL) {
        // Find the node with the lowest f_score in the open set
        Node* current_node = NULL;
        int lowest_f_score = INT_MAX;
        for (int i = 0; i < MAX_X * MAX_Y; i++) {
            Node* node = open_set[i];
            if (node != NULL && node->f_score < lowest_f_score) {
                current_node = node;
                lowest_f_score = node->f_score;
            }
        }

        // Move the current node from the open set to the closed set
        open_set[current_node->point.x + current_node->point.y * MAX_X] = NULL;
        closed_set[current_node->point.x + current_node->point.y * MAX_X] = current_node;

        // Check if the current node is the goal node
        if (current_node->point.x == goal.x && current_node->point.y == goal.y) {
            break;
        }

        // Get the neighbors of the current node
        Point neighbors[4] = {
            {current_node->point.x - 1, current_node->point.y},
            {current_node->point.x + 1, current_node->point.y},
            {current_node->point.x, current_node->point.y - 1},
            {current_node->point.x, current_node->point.y + 1}
        };

        // For each neighbor
        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];

            // If the neighbor is within the grid and is not an obstacle
            if (neighbor.x >= 0 && neighbor.x < MAX_X && neighbor.y >= 0 && neighbor.y < MAX_Y && grid[neighbor.x][neighbor.y] == 0) {
                // Calculate the g_score, h_score, and f_score of the neighbor
                Node* neighbor_node = malloc(sizeof(Node));
                neighbor_node->point = neighbor;
                neighbor_node->g_score = current_node->g_score + 1;
                neighbor_node->h_score = abs(goal.x - neighbor.x) + abs(goal.y - neighbor.y);
                neighbor_node->f_score = neighbor_node->g_score + neighbor_node->h_score;

                // Add the neighbor to the open set if it is not in the closed set
                if (closed_set[neighbor.x + neighbor.y * MAX_X] == NULL) {
                    open_set[neighbor.x + neighbor.y * MAX_X] = neighbor_node;
                }
            }
        }
    }

    // Print the path
    Node* current_node = closed_set[goal.x + goal.y * MAX_X];
    while (current_node != NULL) {
        printf("(%d, %d)\n", current_node->point.x, current_node->point.y);
        current_node = closed_set[current_node->point.x + current_node->point.y * MAX_X];
    }

    return 0;
}