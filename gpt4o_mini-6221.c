//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '*'
#define EMPTY '.'

typedef struct {
    int x, y;
} Point;

typedef struct Node {
    Point position;
    int g_cost; // Cost from start to this node
    int h_cost; // Heuristic cost to the goal
    int f_cost; // Total cost (g + h)
    struct Node* parent;
} Node;

Node* open_list[WIDTH * HEIGHT];
int open_list_size;

// Function to generate the heuristic cost
int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

// Function to check if a point is inside the grid
bool is_in_bounds(Point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT;
}

// Function to check if a point is an obstacle
bool is_obstacle(char grid[HEIGHT][WIDTH], Point p) {
    return grid[p.y][p.x] == OBSTACLE;
}

// Function to find a node in the open list
Node* find_in_open_list(Point position) {
    for (int i = 0; i < open_list_size; i++) {
        if (open_list[i]->position.x == position.x && open_list[i]->position.y == position.y) {
            return open_list[i];
        }
    }
    return NULL;
}

// Comparison function for sorting open list (based on f_cost)
int compare_nodes(const void* a, const void* b) {
    return ((Node*)a)->f_cost - ((Node*)b)->f_cost;
}

// A* Pathfinding algorithm
bool a_star(char grid[HEIGHT][WIDTH], Point start, Point goal) {
    Node start_node = {start, 0, heuristic(start, goal), 0, NULL};
    open_list[open_list_size++] = &start_node;

    while (open_list_size > 0) {
        qsort(open_list, open_list_size, sizeof(Node*), compare_nodes);

        Node* current_node = open_list[0];
        if (current_node->position.x == goal.x && current_node->position.y == goal.y) {
            printf("Path found!\n");
            return true; // Path found
        }

        // Remove current_node from open_list
        open_list_size--;
        for (int i = 0; i < open_list_size; i++) {
            open_list[i] = open_list[i + 1];
        }

        // Explore neighbors (up, down, left, right)
        Point directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            Point neighbor = {current_node->position.x + directions[i].x, current_node->position.y + directions[i].y};
            if (is_in_bounds(neighbor) && !is_obstacle(grid, neighbor)) {
                Node* neighbor_node = find_in_open_list(neighbor);
                int g_cost = current_node->g_cost + 1;
                if (!neighbor_node) {  // If neighbor is not in open list
                    neighbor_node = (Node*)malloc(sizeof(Node));
                    neighbor_node->position = neighbor;
                    neighbor_node->g_cost = g_cost;
                    neighbor_node->h_cost = heuristic(neighbor, goal);
                    neighbor_node->f_cost = neighbor_node->g_cost + neighbor_node->h_cost;
                    neighbor_node->parent = current_node;
                    open_list[open_list_size++] = neighbor_node;
                } else if (g_cost < neighbor_node->g_cost) { // If a better path is found
                    neighbor_node->g_cost = g_cost;
                    neighbor_node->f_cost = neighbor_node->g_cost + neighbor_node->h_cost;
                    neighbor_node->parent = current_node;
                }
            }
        }
    }

    printf("No path found.\n");
    return false; // No path found
}

// Function to initialize the grid
void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
    // Adding some obstacles
    grid[2][3] = OBSTACLE;
    grid[2][4] = OBSTACLE;
    grid[4][4] = OBSTACLE;
    grid[5][1] = OBSTACLE;
    grid[6][5] = OBSTACLE;
}

int main() {
    char grid[HEIGHT][WIDTH];
    initialize_grid(grid);

    Point start = {0, 0}; // Start position
    Point goal = {9, 9};  // Goal position

    if (a_star(grid, start, goal)) {
        printf("Successfully navigated through the neon cityscape!\n");
    }

    return 0;
}