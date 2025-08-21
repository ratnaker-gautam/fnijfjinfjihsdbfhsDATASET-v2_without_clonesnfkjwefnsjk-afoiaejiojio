//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_WIDTH  80
#define MAP_HEIGHT 25

#define START_X 1
#define START_Y 1
#define END_X   78
#define END_Y   23

typedef struct Node {
    int x, y;
    int f, g, h;
    struct Node *parent;
} Node;

int map[MAP_HEIGHT][MAP_WIDTH];
Node *open[MAP_HEIGHT * MAP_WIDTH];
int open_size;
Node *closed[MAP_HEIGHT * MAP_WIDTH];
int closed_size;

Node *start_node;
Node *end_node;

int heuristic(Node *node) {
    return abs(node->x - end_node->x) + abs(node->y - end_node->y);
}

int is_valid(int x, int y) {
    return x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT && map[y][x] == 0;
}

int is_open(Node *node) {
    for (int i = 0; i < open_size; i++) {
        if (open[i] == node) {
            return 1;
        }
    }
    return 0;
}

int is_closed(Node *node) {
    for (int i = 0; i < closed_size; i++) {
        if (closed[i] == node) {
            return 1;
        }
    }
    return 0;
}

void add_to_open(Node *node) {
    if (!is_open(node) && !is_closed(node)) {
        node->f = node->g + node->h;
        open[open_size++] = node;
    }
}

void add_to_closed(Node *node) {
    if (!is_closed(node)) {
        closed[closed_size++] = node;
    }
}

Node *get_lowest_f() {
    Node *lowest = NULL;
    for (int i = 0; i < open_size; i++) {
        if (lowest == NULL || open[i]->f < lowest->f) {
            lowest = open[i];
        }
    }
    return lowest;
}

void remove_from_open(Node *node) {
    for (int i = 0; i < open_size; i++) {
        if (open[i] == node) {
            open[i] = open[open_size - 1];
            open_size--;
            break;
        }
    }
}

int main() {
    // Initialize the map
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = 0;
        }
    }

    // Add obstacles to the map
    map[10][10] = 1;
    map[10][11] = 1;
    map[10][12] = 1;
    map[11][10] = 1;
    map[11][12] = 1;
    map[12][10] = 1;
    map[12][11] = 1;
    map[12][12] = 1;

    // Initialize the start and end nodes
    start_node = (Node *)malloc(sizeof(Node));
    start_node->x = START_X;
    start_node->y = START_Y;
    start_node->g = 0;
    start_node->h = heuristic(start_node);
    start_node->f = start_node->g + start_node->h;
    start_node->parent = NULL;

    end_node = (Node *)malloc(sizeof(Node));
    end_node->x = END_X;
    end_node->y = END_Y;
    end_node->g = 0;
    end_node->h = 0;
    end_node->f = end_node->g + end_node->h;
    end_node->parent = NULL;

    // Initialize the open and closed lists
    open_size = 0;
    closed_size = 0;

    // Add the start node to the open list
    add_to_open(start_node);

    // A* loop
    while (open_size > 0) {
        // Get the node with the lowest f-cost
        Node *current = get_lowest_f();

        // Remove the current node from the open list
        remove_from_open(current);

        // Add the current node to the closed list
        add_to_closed(current);

        // Check if the current node is the end node
        if (current == end_node) {
            // Found the path!
            break;
        }

        // Explore the neighbors of the current node
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }

                int x = current->x + i;
                int y = current->y + j;

                if (is_valid(x, y)) {
                    Node *neighbor = (Node *)malloc(sizeof(Node));
                    neighbor->x = x;
                    neighbor->y = y;
                    neighbor->g = current->g + 1;
                    neighbor->h = heuristic(neighbor);
                    neighbor->f = neighbor->g + neighbor->h;
                    neighbor->parent = current;

                    add_to_open(neighbor);
                }
            }
        }
    }

    // Print the path
    Node *node = end_node;
    while (node != NULL) {
        printf("(%d, %d)\n", node->x, node->y);
        node = node->parent;
    }

    // Free the memory
    free(start_node);
    free(end_node);
    for (int i = 0; i < open_size; i++) {
        free(open[i]);
    }
    for (int i = 0; i < closed_size; i++) {
        free(closed[i]);
    }

    return 0;
}