//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 10
#define OBSTACLE '*'
#define EMPTY ' '
#define PATH 'o'
#define START 'S'
#define GOAL 'G'

typedef struct Node {
    int x, y;
    float f_cost;
    float g_cost;
    float h_cost;
    struct Node *parent;
} Node;

Node *create_node(int x, int y, float g, float h, Node *parent) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->g_cost = g;
    node->h_cost = h;
    node->f_cost = g + h;
    node->parent = parent;
    return node;
}

float heuristic(int x1, int y1, int x2, int y2) {
    return fabs(x1 - x2) + fabs(y1 - y2);
}

bool is_in_bounds(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

bool is_walkable(char grid[HEIGHT][WIDTH], int x, int y) {
    return grid[y][x] != OBSTACLE;
}

void reconstruct_path(Node *node, char grid[HEIGHT][WIDTH]) {
    while (node != NULL) {
        if (grid[node->y][node->x] != START && grid[node->y][node->x] != GOAL) {
            grid[node->y][node->x] = PATH;
        }
        node = node->parent;
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
}

Node *find_path(char grid[HEIGHT][WIDTH], int start_x, int start_y, int goal_x, int goal_y) {
    Node *open_list[WIDTH * HEIGHT];
    Node *closed_list[WIDTH * HEIGHT];
    int open_count = 0, closed_count = 0;

    Node *start_node = create_node(start_x, start_y, 0, heuristic(start_x, start_y, goal_x, goal_y), NULL);
    open_list[open_count++] = start_node;

    while (open_count > 0) {
        // Find node with lowest f_cost
        int current_index = 0;
        for (int i = 1; i < open_count; i++) {
            if (open_list[i]->f_cost < open_list[current_index]->f_cost) {
                current_index = i;
            }
        }

        Node *current_node = open_list[current_index];
        if (current_node->x == goal_x && current_node->y == goal_y) {
            return current_node;  // Return the final node if goal reached
        }

        // Move current node to closed list
        closed_list[closed_count++] = current_node;
        open_count--;
        for (int i = current_index; i < open_count; i++) {
            open_list[i] = open_list[i + 1];
        }

        // Generate neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) + abs(dy) == 1) { // Skip diagonal neighbors
                    int neighbor_x = current_node->x + dx;
                    int neighbor_y = current_node->y + dy;
                    if (is_in_bounds(neighbor_x, neighbor_y) && is_walkable(grid, neighbor_x, neighbor_y)) {
                        float g_cost = current_node->g_cost + 1;
                        float h_cost = heuristic(neighbor_x, neighbor_y, goal_x, goal_y);
                        Node *neighbor_node = create_node(neighbor_x, neighbor_y, g_cost, h_cost, current_node);

                        // Check if neighbor is already in closed list
                        bool skip = false;
                        for (int j = 0; j < closed_count; j++) {
                            if (closed_list[j]->x == neighbor_x && closed_list[j]->y == neighbor_y) {
                                skip = true;
                                break;
                            }
                        }
                        if (skip) {
                            free(neighbor_node);
                            continue;
                        }

                        // Check if neighbor is in open list and if it has a lower g cost
                        skip = false;
                        for (int j = 0; j < open_count; j++) {
                            if (open_list[j]->x == neighbor_x && open_list[j]->y == neighbor_y) {
                                if (g_cost >= open_list[j]->g_cost) {
                                    skip = true;
                                } else {
                                    free(open_list[j]); // Free old node
                                    open_list[j] = neighbor_node; // Use the new one
                                }
                                break;
                            }
                        }
                        if (!skip) {
                            open_list[open_count++] = neighbor_node; // Add new neighbor to open list
                        } else {
                            free(neighbor_node); // If skipped, free the memory
                        }
                    }
                }
            }
        }
    }

    return NULL; // No path found
}

int main() {
    // Set up the environment
    char grid[HEIGHT][WIDTH] = {
        "S       *****     ",
        " * *****         G",
        "          ********",
        "  ********        ",
        "  *              *",
        "  ************   *",
        "          *      *",
        "**********       *",
        "                * ",
        "***************** "
    };

    printf("Initial Grid:\n");
    print_grid(grid);

    int start_x = 1, start_y = 0;
    int goal_x = 15, goal_y = 1;

    Node *result = find_path(grid, start_x, start_y, goal_x, goal_y);
    if (result) {
        reconstruct_path(result, grid);
        printf("\nGrid with Path:\n");
        print_grid(grid);
    } else {
        printf("No path found!\n");
    }

    return 0;
}