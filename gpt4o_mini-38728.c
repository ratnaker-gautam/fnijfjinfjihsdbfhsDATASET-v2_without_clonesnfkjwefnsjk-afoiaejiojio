//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define GRID_SIZE 10
#define OPEN_LIST_SIZE 100

typedef struct Node {
    int x, y;
    int g_cost, h_cost, f_cost;
    struct Node* parent;
} Node;

Node* open_list[OPEN_LIST_SIZE];
int open_list_count = 0;
bool grid[GRID_SIZE][GRID_SIZE];

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = true; // All cells are walkable
        }
    }
    // Let's create some obstacles
    grid[4][4] = false;
    grid[4][5] = false;
    grid[4][6] = false;
    grid[5][4] = false;
    grid[6][4] = false;
}

int calculate_h(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

Node* create_node(int x, int y, Node* parent, int g_cost, int h_cost) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->g_cost = g_cost;
    node->h_cost = h_cost;
    node->f_cost = g_cost + h_cost;
    node->parent = parent;
    return node;
}

bool is_in_open_list(Node* node) {
    for (int i = 0; i < open_list_count; i++) {
        if (open_list[i]->x == node->x && open_list[i]->y == node->y) {
            return true;
        }
    }
    return false;
}

void add_to_open_list(Node* node) {
    open_list[open_list_count++] = node;
}

Node* get_lowest_f_cost_node() {
    Node* lowest = NULL;
    for (int i = 0; i < open_list_count; i++) {
        if (lowest == NULL || open_list[i]->f_cost < lowest->f_cost) {
            lowest = open_list[i];
        }
    }
    return lowest;
}

void remove_node_from_open_list(Node* node) {
    for (int i = 0; i < open_list_count; i++) {
        if (open_list[i] == node) {
            for (int j = i; j < open_list_count - 1; j++) {
                open_list[j] = open_list[j + 1];
            }
            open_list_count--;
            return;
        }
    }
}

bool is_walkable(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y]);
}

void print_path(Node* node) {
    if (node == NULL) {
        return;
    }
    print_path(node->parent);
    printf("-> (%d, %d) ", node->x, node->y);
}

void pathfinding(int start_x, int start_y, int target_x, int target_y) {
    Node* start_node = create_node(start_x, start_y, NULL, 0, calculate_h(start_x, start_y, target_x, target_y));
    add_to_open_list(start_node);

    while (open_list_count > 0) {
        Node* current_node = get_lowest_f_cost_node();
        if (current_node->x == target_x && current_node->y == target_y) {
            printf("Found path: ");
            print_path(current_node);
            printf("\n");
            return;
        }

        remove_node_from_open_list(current_node);

        // Check surrounding nodes
        for (int x_offset = -1; x_offset <= 1; x_offset++) {
            for (int y_offset = -1; y_offset <= 1; y_offset++) {
                if (abs(x_offset) + abs(y_offset) == 1) { // Only check horizontal and vertical
                    int new_x = current_node->x + x_offset;
                    int new_y = current_node->y + y_offset;

                    if (is_walkable(new_x, new_y)) {
                        int new_g_cost = current_node->g_cost + 1;
                        int new_h_cost = calculate_h(new_x, new_y, target_x, target_y);

                        Node* neighbor = create_node(new_x, new_y, current_node, new_g_cost, new_h_cost);
                        if (!is_in_open_list(neighbor)) {
                            add_to_open_list(neighbor);
                        } else {
                            free(neighbor); // If already in open list, no need to keep the new instance
                        }
                    }
                }
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    printf("Welcome to the A* Pathfinding Program!\n");
    initialize_grid();
    int start_x = 0, start_y = 0; // Starting point
    int target_x = 9, target_y = 9; // Target point

    pathfinding(start_x, start_y, target_x, target_y);
    // Free allocated memory from open list
    for (int i = 0; i < open_list_count; i++) {
        free(open_list[i]);
    }

    return 0;
}