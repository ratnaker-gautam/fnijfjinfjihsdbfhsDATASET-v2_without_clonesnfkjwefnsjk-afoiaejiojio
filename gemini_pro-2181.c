//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

// Grid dimensions
#define ROWS 5
#define COLS 5

// Cell values
#define START 'S'
#define DEST 'D'
#define WALL '#'
#define OPEN '.'
#define CLOSED 'X'

// Directions
typedef struct {
    int dx;
    int dy;
} Direction;

Direction directions[] = {
    {-1, 0},  // North
    {0, 1},   // East
    {1, 0},   // South
    {0, -1},  // West
};

// Node struct
typedef struct {
    int x;
    int y;
    int g;  // Cost from start
    int h;  // Heuristic cost to destination
    int f;  // Total cost
    struct Node *parent;
} Node;

// Create a new node
Node *create_node(int x, int y, int g, int h, Node *parent) {
    Node *node = malloc(sizeof(Node));
    if (!node) {
        return NULL;
    }
    node->x = x;
    node->y = y;
    node->g = g;
    node->h = h;
    node->f = node->g + node->h;
    node->parent = parent;
    return node;
}

// Destroy a node
void destroy_node(Node *node) {
    free(node);
}

// Get the neighbors of a node
Node **get_neighbors(Node *node, char grid[ROWS][COLS]) {
    int num_neighbors = 4;
    Node **neighbors = malloc(sizeof(Node *) * num_neighbors);
    if (!neighbors) {
        return NULL;
    }
    for (int i = 0; i < num_neighbors; i++) {
        int x = node->x + directions[i].dx;
        int y = node->y + directions[i].dy;
        if (x >= 0 && x < ROWS && y >= 0 && y < COLS && grid[x][y] != WALL) {
            neighbors[i] = create_node(x, y, node->g + 1, abs(x - node->x) + abs(y - node->y), node);
        } else {
            neighbors[i] = NULL;
        }
    }
    return neighbors;
}

// Find the start and destination nodes
Node *find_start_and_dest(char grid[ROWS][COLS]) {
    Node *start = NULL;
    Node *dest = NULL;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == START) {
                start = create_node(i, j, 0, 0, NULL);
            } else if (grid[i][j] == DEST) {
                dest = create_node(i, j, 0, 0, NULL);
            }
        }
    }
    return start;
}

// A* algorithm
Node *a_star(char grid[ROWS][COLS], Node *start, Node *dest) {
    // Open and closed lists
    Node **open_list = malloc(sizeof(Node *) * ROWS * COLS);
    Node **closed_list = malloc(sizeof(Node *) * ROWS * COLS);
    if (!open_list || !closed_list) {
        return NULL;
    }
    int open_list_size = 0;
    int closed_list_size = 0;

    // Add start node to open list
    open_list[open_list_size++] = start;

    // While open list is not empty
    while (open_list_size > 0) {
        // Get the node with the lowest f cost
        Node *current = open_list[0];
        for (int i = 1; i < open_list_size; i++) {
            if (open_list[i]->f < current->f) {
                current = open_list[i];
            }
        }

        // If the current node is the destination, return it
        if (current->x == dest->x && current->y == dest->y) {
            return current;
        }

        // Move current node from open list to closed list
        open_list_size--;
        closed_list[closed_list_size++] = current;

        // Get the neighbors of the current node
        Node **neighbors = get_neighbors(current, grid);

        // For each neighbor
        for (int i = 0; i < 4; i++) {
            if (neighbors[i]) {
                // If the neighbor is not in the closed list
                bool in_closed_list = false;
                for (int j = 0; j < closed_list_size; j++) {
                    if (neighbors[i]->x == closed_list[j]->x && neighbors[i]->y == closed_list[j]->y) {
                        in_closed_list = true;
                        break;
                    }
                }
                if (!in_closed_list) {
                    // Add the neighbor to the open list if it is not already there
                    bool in_open_list = false;
                    for (int j = 0; j < open_list_size; j++) {
                        if (neighbors[i]->x == open_list[j]->x && neighbors[i]->y == open_list[j]->y) {
                            in_open_list = true;
                            break;
                        }
                    }
                    if (!in_open_list) {
                        open_list[open_list_size++] = neighbors[i];
                    }
                }
            }
        }

        // Free the neighbors
        free(neighbors);
    }

    // Failed to find a path
    return NULL;
}

// Print the grid
void print_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Create the grid
    char grid[ROWS][COLS] = {
        {START, OPEN, OPEN, OPEN, OPEN},
        {OPEN, WALL, WALL, WALL, OPEN},
        {OPEN, WALL, OPEN, WALL, OPEN},
        {OPEN, WALL, OPEN, WALL, OPEN},
        {OPEN, OPEN, DEST, OPEN, OPEN},
    };

    // Find the start and destination nodes
    Node *start = find_start_and_dest(grid);

    // Run the A* algorithm
    Node *dest = a_star(grid, start, find_start_and_dest(grid));

    // Print the grid with the path
    if (dest) {
        while (dest) {
            grid[dest->x][dest->y] = '*';
            dest = dest->parent;
        }
    }
    print_grid(grid);

    // Free the start and destination nodes
    destroy_node(start);
    destroy_node(dest);

    return 0;
}