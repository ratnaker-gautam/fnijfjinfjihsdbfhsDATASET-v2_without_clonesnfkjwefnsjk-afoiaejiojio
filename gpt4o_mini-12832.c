//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE -1
#define EMPTY 0
#define START 2
#define GOAL 3

typedef struct {
    int x, y;
    float g_cost;
    float h_cost;
    float f_cost;
    struct Node* parent;
} Node;

typedef struct {
    Node* nodes[WIDTH * HEIGHT];
    int count;
} OpenList;

Node grid[HEIGHT][WIDTH];
int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
Node* start_node;
Node* goal_node;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].x = j;
            grid[i][j].y = i;
            grid[i][j].g_cost = 0;
            grid[i][j].h_cost = 0;
            grid[i][j].f_cost = 0;
            grid[i][j].parent = NULL;
            if ((i == 1 && j > 2 && j < 7) || (i == 5 && j > 4)) {
                grid[i][j].g_cost = OBSTACLE; // mark obstacles
            }
        }
    }
    // Define start and goal
    grid[0][0].g_cost = START; // Start
    grid[HEIGHT - 1][WIDTH - 1].g_cost = GOAL; // Goal
    start_node = &grid[0][0];
    goal_node = &grid[HEIGHT - 1][WIDTH - 1];
}

float heuristic(Node* a, Node* b) {
    return hypotf(a->x - b->x, a->y - b->y);
}

void add_to_open_list(OpenList* open_list, Node* node) {
    open_list->nodes[open_list->count++] = node;
}

Node* get_lowest_f_cost(OpenList* open_list) {
    Node* lowest = open_list->nodes[0];
    for (int i = 1; i < open_list->count; i++) {
        if (open_list->nodes[i]->f_cost < lowest->f_cost) {
            lowest = open_list->nodes[i];
        }
    }
    return lowest;
}

int is_in_open_list(OpenList* open_list, Node* node) {
    for (int i = 0; i < open_list->count; i++) {
        if (open_list->nodes[i] == node) {
            return 1; // found
        }
    }
    return 0; // not found
}

void reconstruct_path(Node* current_node) {
    while (current_node) {
        printf("(%d,%d) ", current_node->x, current_node->y);
        current_node = current_node->parent;
    }
    printf("\n");
}

void a_star_pathfinding() {
    OpenList open_list;
    open_list.count = 0;

    add_to_open_list(&open_list, start_node);
    
    while (open_list.count > 0) {
        Node* current_node = get_lowest_f_cost(&open_list);

        if (current_node == goal_node) {
            printf("Path found: ");
            reconstruct_path(current_node);
            return;
        }

        // Remove current node from open list
        for (int i = 0; i < open_list.count; i++) {
            if (open_list.nodes[i] == current_node) {
                open_list.nodes[i] = open_list.nodes[--open_list.count];
                break;
            }
        }

        // Explore neighbours
        for (int i = 0; i < 4; i++) {
            int neighbor_x = current_node->x + directions[i][0];
            int neighbor_y = current_node->y + directions[i][1];

            if (neighbor_x >= 0 && neighbor_x < WIDTH && neighbor_y >= 0 && neighbor_y < HEIGHT) {
                if (grid[neighbor_y][neighbor_x].g_cost == OBSTACLE) {
                    continue; // skip obstacles
                }

                float tentative_g_cost = current_node->g_cost + 1;

                if (!is_in_open_list(&open_list, &grid[neighbor_y][neighbor_x]) || tentative_g_cost < grid[neighbor_y][neighbor_x].g_cost) {
                    grid[neighbor_y][neighbor_x].g_cost = tentative_g_cost;
                    grid[neighbor_y][neighbor_x].h_cost = heuristic(&grid[neighbor_y][neighbor_x], goal_node);
                    grid[neighbor_y][neighbor_x].f_cost = grid[neighbor_y][neighbor_x].g_cost + grid[neighbor_y][neighbor_x].h_cost;
                    grid[neighbor_y][neighbor_x].parent = current_node;

                    if (!is_in_open_list(&open_list, &grid[neighbor_y][neighbor_x])) {
                        add_to_open_list(&open_list, &grid[neighbor_y][neighbor_x]);
                    }
                }
            }
        }
    }

    printf("No path found\n");
}

int main() {
    init_grid();
    a_star_pathfinding();
    return 0;
}