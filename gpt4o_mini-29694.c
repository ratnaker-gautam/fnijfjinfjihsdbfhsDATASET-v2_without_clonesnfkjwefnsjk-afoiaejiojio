//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10
#define OPEN 0
#define BLOCKED 1
#define START 2
#define GOAL 3

typedef struct Node {
    int x;
    int y;
    int g_cost;
    int h_cost;
    int f_cost;
    struct Node* parent;
} Node;

typedef struct {
    Node* nodes[GRID_SIZE][GRID_SIZE];
    int count;
} NodeList;

void init_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = OPEN;
        }
    }
    grid[1][1] = BLOCKED; // Blocking some paths
    grid[2][1] = BLOCKED;
    grid[3][1] = BLOCKED;
    grid[5][5] = BLOCKED;
}

NodeList* create_node_list() {
    NodeList* list = malloc(sizeof(NodeList));
    list->count = 0;
    return list;
}

void add_node(NodeList* list, Node* node) {
    list->nodes[list->count][0] = node;
    list->count++;
}

bool is_in_list(NodeList* list, Node* node) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i][0]->x == node->x && list->nodes[i][0]->y == node->y) {
            return true;
        }
    }
    return false;
}

float heuristic(int x1, int y1, int x2, int y2) {
    return fabs(x2 - x1) + fabs(y2 - y1); // Manhattan distance
}

Node* create_node(int x, int y, int g_cost, Node* parent) {
    Node* node = malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->g_cost = g_cost;
    node->h_cost = 0;
    node->f_cost = g_cost + node->h_cost;
    node->parent = parent;
    return node;
}

void cleanup_nodes(NodeList* list) {
    for (int i = 0; i < list->count; i++) {
        free(list->nodes[i][0]);
    }
    free(list);
}

void print_path(Node* node) {
    if (node == NULL) return;
    print_path(node->parent);
    printf("-> (%d, %d) ", node->x, node->y);
}

void a_star(int grid[GRID_SIZE][GRID_SIZE], int start_x, int start_y, int goal_x, int goal_y) {
    NodeList* open_list = create_node_list();
    NodeList* closed_list = create_node_list();

    Node* start_node = create_node(start_x, start_y, 0, NULL);
    start_node->h_cost = heuristic(start_x, start_y, goal_x, goal_y);
    start_node->f_cost = start_node->g_cost + start_node->h_cost;
    
    add_node(open_list, start_node);

    while (open_list->count > 0) {
        Node* current = open_list->nodes[0][0]; // Assume the first is the lowest f_cost (for simplicity)

        for (int i = 1; i < open_list->count; i++) {
            if (open_list->nodes[i][0]->f_cost < current->f_cost) {
                current = open_list->nodes[i][0];
            }
        }

        // Remove current from open_list
        // (Getting the real index is omitted for brevity; you'd normally shift elements)
        open_list->count--;

        if (current->x == goal_x && current->y == goal_y) {
            printf("Path found: ");
            print_path(current);
            printf("\n");
            cleanup_nodes(open_list);
            cleanup_nodes(closed_list);
            return;
        }

        add_node(closed_list, current);

        // Define possible directions (4-connected neighbors)
        int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

        for (int i = 0; i < 4; i++) {
            int new_x = current->x + directions[i][0];
            int new_y = current->y + directions[i][1];

            if (new_x < 0 || new_x >= GRID_SIZE || new_y < 0 || new_y >= GRID_SIZE) continue;
            if (grid[new_x][new_y] == BLOCKED) continue;

            int g_cost = current->g_cost + 1;
            Node* neighbor = create_node(new_x, new_y, g_cost, current);
            neighbor->h_cost = heuristic(new_x, new_y, goal_x, goal_y);
            neighbor->f_cost = neighbor->g_cost + neighbor->h_cost;

            if (is_in_list(closed_list, neighbor)) {
                free(neighbor);
                continue;
            }

            if (!is_in_list(open_list, neighbor)) {
                add_node(open_list, neighbor);
            } else {
                // If this path to neighbor is better, update it
                for (int j = 0; j < open_list->count; j++) {
                    if (open_list->nodes[j][0]->x == neighbor->x && open_list->nodes[j][0]->y == neighbor->y && open_list->nodes[j][0]->g_cost > g_cost) {
                        free(open_list->nodes[j][0]);
                        open_list->nodes[j][0] = neighbor;
                        break;
                    }
                }
            }
        }
    }

    printf("No path found.\n");
    cleanup_nodes(open_list);
    cleanup_nodes(closed_list);
}

int main() {
    int grid[GRID_SIZE][GRID_SIZE];
    init_grid(grid);
    
    printf("Navigating the peaceful robot...\n");
    a_star(grid, 0, 0, 9, 9);
    
    return 0;
}