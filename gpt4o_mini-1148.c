//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES WIDTH * HEIGHT

typedef struct Node {
    int x, y;
    float g_cost; // Distance from start
    float h_cost; // Heuristic (estimated distance to end)
    float f_cost; // Total cost
    struct Node* parent;
    bool walkable;
} Node;

Node grid[WIDTH][HEIGHT];
Node* open_list[MAX_NODES];
int open_list_size = 0;

float heuristic(Node* a, Node* b) {
    // Using Manhattan distance as heuristic
    return fabsf(a->x - b->x) + fabsf(a->y - b->y);
}

void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[x][y].x = x;
            grid[x][y].y = y;
            grid[x][y].g_cost = 0;
            grid[x][y].h_cost = 0;
            grid[x][y].f_cost = 0;
            grid[x][y].parent = NULL;
            grid[x][y].walkable = true; // All nodes are walkable initially
        }
    }
}

void add_to_open_list(Node* node) {
    open_list[open_list_size++] = node;
}

void remove_from_open_list(Node* node) {
    for (int i = 0; i < open_list_size; i++) {
        if (open_list[i] == node) {
            open_list[i] = open_list[--open_list_size];
            break;
        }
    }
}

Node* find_lowest_f_cost_node() {
    Node* lowest = NULL;
    for (int i = 0; i < open_list_size; i++) {
        if (lowest == NULL || open_list[i]->f_cost < lowest->f_cost) {
            lowest = open_list[i];
        }
    }
    return lowest;
}

void reconstruct_path(Node* node) {
    if (node == NULL) return;
    reconstruct_path(node->parent);
    printf("(%d, %d) -> ", node->x, node->y);
}

bool a_star(Node* start, Node* end) {
    add_to_open_list(start);

    while (open_list_size > 0) {
        Node* current = find_lowest_f_cost_node();
        
        if (current == end) {
            printf("Path found: ");
            reconstruct_path(current);
            printf("Goal\n");
            return true;
        }

        remove_from_open_list(current);

        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue; // Skip the current node
                if (fabsf(dx) + fabsf(dy) != 1) continue; // Skip diagonal moves

                int neighbor_x = current->x + dx;
                int neighbor_y = current->y + dy;

                if (neighbor_x < 0 || neighbor_x >= WIDTH || 
                    neighbor_y < 0 || neighbor_y >= HEIGHT || 
                    !grid[neighbor_x][neighbor_y].walkable) {
                    continue; // Out of bounds or not walkable
                }

                Node* neighbor = &grid[neighbor_x][neighbor_y];
                float tentative_g_cost = current->g_cost + 1; // Assume cost to move is always 1

                if (tentative_g_cost < neighbor->g_cost || neighbor->parent == NULL) {
                    neighbor->parent = current;
                    neighbor->g_cost = tentative_g_cost;
                    neighbor->h_cost = heuristic(neighbor, end);
                    neighbor->f_cost = neighbor->g_cost + neighbor->h_cost;

                    // Add to open list if not already
                    bool in_open_list = false;
                    for (int i = 0; i < open_list_size; i++) {
                        if (open_list[i] == neighbor) {
                            in_open_list = true;
                            break;
                        }
                    }
                    if (!in_open_list) {
                        add_to_open_list(neighbor);
                    }
                }
            }
        }
    }

    printf("No path found.\n");
    return false;
}

int main() {
    initialize_grid();

    // Mark some nodes as non-walkable (obstacles)
    grid[3][3].walkable = false;
    grid[3][4].walkable = false;
    grid[3][5].walkable = false;
    
    Node* start = &grid[0][0];
    Node* end = &grid[9][9];

    // Perform A* pathfinding
    a_star(start, end);

    return 0;
}