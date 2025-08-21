//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES (WIDTH * HEIGHT)

typedef struct Node {
    int x, y;
    int g; // Cost from start to this node
    int h; // Heuristic cost from this node to the goal
    struct Node* parent;
    bool walkable;
} Node;

Node grid[WIDTH][HEIGHT];
Node* open_set[MAX_NODES];
int open_set_size = 0;
Node* closed_set[MAX_NODES];
int closed_set_size = 0;

void initialize_grid() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y].x = x;
            grid[x][y].y = y;
            grid[x][y].g = INT_MAX;
            grid[x][y].h = 0;
            grid[x][y].parent = NULL;
            grid[x][y].walkable = true;  // All nodes are walkable by default
        }
    }
}

void set_obstacle(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[x][y].walkable = false;
    }
}

int heuristic(Node* a, Node* b) {
    return abs(a->x - b->x) + abs(a->y - b->y); // Manhattan distance
}

void add_to_open_set(Node* node) {
    open_set[open_set_size++] = node;
}

bool in_open_set(Node* node) {
    for (int i = 0; i < open_set_size; i++) {
        if (open_set[i] == node) {
            return true;
        }
    }
    return false;
}

bool in_closed_set(Node* node) {
    for (int i = 0; i < closed_set_size; i++) {
        if (closed_set[i] == node) {
            return true;
        }
    }
    return false;
}

void remove_from_open_set(Node* node) {
    for (int i = 0; i < open_set_size; i++) {
        if (open_set[i] == node) {
            open_set[i] = open_set[--open_set_size];
            return;
        }
    }
}

Node* get_lowest_f_score() {
    Node* lowest = open_set[0];

    for (int i = 1; i < open_set_size; i++) {
        if ((open_set[i]->g + open_set[i]->h) < (lowest->g + lowest->h)) {
            lowest = open_set[i];
        }
    }
    return lowest;
}

void construct_path(Node* current) {
    while (current != NULL) {
        printf("Path Node: (%d, %d)\n", current->x, current->y);
        current = current->parent;
    }
}

void a_star(Node* start, Node* goal) {
    start->g = 0;
    start->h = heuristic(start, goal);
    add_to_open_set(start);

    while (open_set_size > 0) {
        Node* current = get_lowest_f_score();
        
        if (current == goal) {
            construct_path(current);
            return;
        }

        remove_from_open_set(current);
        closed_set[closed_set_size++] = current;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0 && dy == 0) || (abs(dx) == abs(dy))) continue; // skip diagonals and self

                int neighbor_x = current->x + dx;
                int neighbor_y = current->y + dy;

                if (neighbor_x >= 0 && neighbor_x < WIDTH && neighbor_y >= 0 && neighbor_y < HEIGHT) {
                    Node* neighbor = &grid[neighbor_x][neighbor_y];
                    
                    if (!neighbor->walkable || in_closed_set(neighbor)) continue;

                    int tentative_g = current->g + 1; // g cost

                    if (!in_open_set(neighbor)) {
                        add_to_open_set(neighbor);
                    } else if (tentative_g >= neighbor->g) {
                        continue; // Not a better path
                    }

                    neighbor->parent = current;
                    neighbor->g = tentative_g;
                    neighbor->h = heuristic(neighbor, goal);
                }
            }
        }
    }

    printf("No path found!\n");
}

int main() {
    initialize_grid();
    set_obstacle(2, 1);
    set_obstacle(2, 2);
    set_obstacle(2, 3);
    set_obstacle(3, 3);

    Node* start = &grid[0][0];
    Node* goal = &grid[5][5];

    a_star(start, goal);

    return 0;
}