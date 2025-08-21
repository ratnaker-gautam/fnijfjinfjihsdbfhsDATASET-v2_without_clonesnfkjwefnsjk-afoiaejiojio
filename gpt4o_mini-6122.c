//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES (WIDTH * HEIGHT)
#define INF INT_MAX

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int g; // Cost from start to current node
    int h; // Heuristic cost to goal
    int f; // Total cost
    bool closed; // Is the node closed
    bool open; // Is the node open
} Node;

Node grid[WIDTH][HEIGHT];

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void init_grid() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y].position.x = x;
            grid[x][y].position.y = y;
            grid[x][y].g = INF;
            grid[x][y].h = INF;
            grid[x][y].f = INF;
            grid[x][y].closed = false;
            grid[x][y].open = false;
        }
    }
}

void set_obstacle(int x, int y) {
    grid[x][y].g = -1; // Mark as obstacle
}

bool is_valid(Node* neighbor) {
    return (neighbor->g != -1 && !neighbor->closed);
}

void a_star(Point start, Point goal) {
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].h = heuristic(start, goal);
    grid[start.x][start.y].f = grid[start.x][start.y].h;
    grid[start.x][start.y].open = true;

    Node* open_set[MAX_NODES];
    int open_count = 0;
    open_set[open_count++] = &grid[start.x][start.y];

    while (open_count > 0) {
        // Find the node with the lowest f score
        int lowest_index = 0;
        for (int i = 1; i < open_count; i++) {
            if (open_set[i]->f < open_set[lowest_index]->f) {
                lowest_index = i;
            }
        }

        Node* current = open_set[lowest_index];

        // If we reached the goal
        if (current->position.x == goal.x && current->position.y == goal.y) {
            printf("Path found to goal (%d, %d) with cost %d\n", goal.x, goal.y, current->g);
            return;
        }

        // Remove current from open set and add to closed set
        current->closed = true;
        open_count--;
        for (int i = lowest_index; i < open_count; i++) {
            open_set[i] = open_set[i + 1];
        }

        // Check neighbors
        Point directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        
        for (int i = 0; i < 4; i++) {
            Point neighbor_position = {current->position.x + directions[i].x, current->position.y + directions[i].y};
            if (neighbor_position.x < 0 || neighbor_position.x >= WIDTH || neighbor_position.y < 0 || neighbor_position.y >= HEIGHT) {
                continue; // Skip out of bounds
            }

            Node* neighbor = &grid[neighbor_position.x][neighbor_position.y];

            if (!is_valid(neighbor)) {
                continue; // Skip obstacles and closed nodes
            }

            int tentative_g = current->g + 1; // Assume cost to neighbor is 1

            if (!neighbor->open || tentative_g < neighbor->g) {
                neighbor->g = tentative_g;
                neighbor->h = heuristic(neighbor->position, goal);
                neighbor->f = neighbor->g + neighbor->h;

                // If neighbor is not in open set, add it
                if (!neighbor->open) {
                    neighbor->open = true;
                    open_set[open_count++] = neighbor;
                }
            }
        }
    }

    printf("No path found to goal (%d, %d)\n", goal.x, goal.y);
}

int main() {
    init_grid();

    // Set obstacles on the grid
    set_obstacle(4, 4);
    set_obstacle(4, 5);
    set_obstacle(5, 4);
    
    Point start = {0, 0};
    Point goal = {6, 6};

    a_star(start, goal);

    return 0;
}