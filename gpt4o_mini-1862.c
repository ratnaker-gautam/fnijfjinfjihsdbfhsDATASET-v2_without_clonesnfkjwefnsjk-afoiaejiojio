//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NUM_CELLS 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    int g_cost;
    int h_cost;
    int f_cost;
    bool walkable;
    bool closed;
    bool opened;
    struct Node* parent;
} Node;

Node grid[WIDTH][HEIGHT];

void init_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[x][y].position.x = x;
            grid[x][y].position.y = y;
            grid[x][y].g_cost = INT_MAX;
            grid[x][y].h_cost = 0;
            grid[x][y].f_cost = INT_MAX;
            grid[x][y].walkable = true;
            grid[x][y].closed = false;
            grid[x][y].opened = false;
            grid[x][y].parent = NULL;
        }
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void add_wall(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[x][y].walkable = false;
    }
}

void reset_node(Node* n) {
    n->g_cost = INT_MAX;
    n->h_cost = 0;
    n->f_cost = INT_MAX;
    n->closed = false;
    n->opened = false;
    n->parent = NULL;
}

void reset_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            reset_node(&grid[x][y]);
        }
    }
}

bool is_within_bounds(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[x][y].walkable) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void pathfinding(Point start, Point goal) {
    Node* open_set[MAX_NUM_CELLS];
    int open_set_size = 0;

    grid[start.x][start.y].g_cost = 0;
    grid[start.x][start.y].h_cost = heuristic(start, goal);
    grid[start.x][start.y].f_cost = grid[start.x][start.y].h_cost;
    grid[start.x][start.y].opened = true;

    open_set[open_set_size++] = &grid[start.x][start.y];

    while (open_set_size > 0) {
        Node* current = open_set[0];
        for (int i = 1; i < open_set_size; i++) {
            if (open_set[i]->f_cost < current->f_cost) {
                current = open_set[i];
            }
        }

        current->closed = true;

        if (current->position.x == goal.x && current->position.y == goal.y) {
            printf("Path found from (%d,%d) to (%d,%d):\n", start.x, start.y, goal.x, goal.y);
            Node* temp = current;
            while (temp != NULL) {
                printf("-> (%d, %d) ", temp->position.x, temp->position.y);
                temp = temp->parent;
            }
            printf("\n");
            return;
        }

        for (int x = -1; x <= 1; x++) {
            for (int y = -1; y <= 1; y++) {
                if (abs(x) + abs(y) == 1) {
                    int neighbor_x = current->position.x + x;
                    int neighbor_y = current->position.y + y;

                    if (is_within_bounds(neighbor_x, neighbor_y) && grid[neighbor_x][neighbor_y].walkable) {
                        Node* neighbor = &grid[neighbor_x][neighbor_y];

                        if (neighbor->closed) continue;

                        int tentative_g_cost = current->g_cost + 1;

                        if (!neighbor->opened || tentative_g_cost < neighbor->g_cost) {
                            neighbor->parent = current;
                            neighbor->g_cost = tentative_g_cost;
                            neighbor->h_cost = heuristic(neighbor->position, goal);
                            neighbor->f_cost = neighbor->g_cost + neighbor->h_cost;

                            if (!neighbor->opened) {
                                neighbor->opened = true;
                                open_set[open_set_size++] = neighbor;
                            }
                        }
                    }
                }
            }
        }
    }
    printf("No path found from (%d,%d) to (%d,%d).\n", start.x, start.y, goal.x, goal.y);
}

int main() {
    init_grid();
    
    // Add some walls in the grid
    add_wall(4, 4);
    add_wall(4, 5);
    add_wall(4, 6);
    add_wall(4, 7);

    Point start = {0, 0};
    Point goal = {7, 7};

    printf("Grid Layout:\n");
    print_grid();

    reset_grid();
    pathfinding(start, goal);

    return 0;
}