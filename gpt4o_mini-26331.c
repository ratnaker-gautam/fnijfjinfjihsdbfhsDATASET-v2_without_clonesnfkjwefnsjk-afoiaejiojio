//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES WIDTH * HEIGHT
#define OBSTACLE 'X'
#define EMPTY ' '

typedef struct Node {
    int x, y;
    float cost_from_start;
    float estimated_cost_to_end;
    struct Node* parent;
    char terrain; 
} Node;

Node grid[WIDTH][HEIGHT];

// Function declarations
void initialize_grid();
float heuristic(int x1, int y1, int x2, int y2);
bool is_valid_node(int x, int y);
void find_path(Node* start, Node* end);
void display_path(Node* end);

int main() {
    initialize_grid();

    Node* start = &grid[0][0];
    Node* end = &grid[9][9];

    find_path(start, end);
    
    return 0;
}

void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[x][y].x = x;
            grid[x][y].y = y;
            grid[x][y].cost_from_start = INFINITY;
            grid[x][y].estimated_cost_to_end = 0;
            grid[x][y].parent = NULL;
            grid[x][y].terrain = EMPTY;
        }
    }

    // Adding obstacles
    grid[1][1].terrain = OBSTACLE;
    grid[1][2].terrain = OBSTACLE;
    grid[1][3].terrain = OBSTACLE;
    grid[3][1].terrain = OBSTACLE;
    grid[5][5].terrain = OBSTACLE;
    grid[6][5].terrain = OBSTACLE;
    grid[7][5].terrain = OBSTACLE;
    grid[8][1].terrain = OBSTACLE;
}

float heuristic(int x1, int y1, int x2, int y2) {
    return fabsf(x1 - x2) + fabsf(y1 - y2); 
}

bool is_valid_node(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[x][y].terrain != OBSTACLE);
}

void find_path(Node* start, Node* end) {
    Node* open_list[MAX_NODES];
    int open_list_count = 0;
    start->cost_from_start = 0;
    start->estimated_cost_to_end = heuristic(start->x, start->y, end->x, end->y);
    open_list[open_list_count++] = start;

    while (open_list_count > 0) {
        Node* current = open_list[0];
        int current_index = 0;

        for (int i = 1; i < open_list_count; i++) {
            if ((open_list[i]->cost_from_start + open_list[i]->estimated_cost_to_end) < 
                (current->cost_from_start + current->estimated_cost_to_end)) {
                current = open_list[i];
                current_index = i;
            }
        }

        if (current == end) {
            display_path(current);
            return;
        }

        open_list[current_index] = open_list[--open_list_count];

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx != 0 || dy != 0) && (abs(dx) + abs(dy) == 1)) {
                    int neighbor_x = current->x + dx;
                    int neighbor_y = current->y + dy;

                    if (is_valid_node(neighbor_x, neighbor_y)) {
                        Node* neighbor = &grid[neighbor_x][neighbor_y];
                        float tentative_cost = current->cost_from_start + 1; // constant cost

                        if (tentative_cost < neighbor->cost_from_start) {
                            neighbor->parent = current;
                            neighbor->cost_from_start = tentative_cost;
                            neighbor->estimated_cost_to_end = heuristic(neighbor->x, neighbor->y, end->x, end->y);

                            bool is_in_open = false;
                            for (int i = 0; i < open_list_count; i++) {
                                if (open_list[i] == neighbor) {
                                    is_in_open = true;
                                    break;
                                }
                            }
                            if (!is_in_open) {
                                open_list[open_list_count++] = neighbor;
                            }
                        }
                    }
                }
            }
        }
    }
    printf("No path found!\n");
}

void display_path(Node* end) {
    Node* current = end;
    printf("Path: ");
    while (current != NULL) {
        printf("(%d,%d) ", current->x, current->y);
        current = current->parent;
    }
    printf("\n");
}