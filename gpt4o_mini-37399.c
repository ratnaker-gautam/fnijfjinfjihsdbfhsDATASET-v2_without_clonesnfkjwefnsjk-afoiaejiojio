//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE 'X'
#define PATH '.'
#define EMPTY ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Point;

typedef struct Node {
    Point point;
    float f, g, h; // f = g + h
    struct Node* parent;
} Node;

char grid[HEIGHT][WIDTH] = {
    {' ', ' ', ' ', ' ', ' ', 'X', ' ', ' ', ' ', ' '},
    {' ', 'X', 'X', ' ', 'X', 'X', ' ', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'X', 'X', 'X', 'X', ' ', 'X', 'X', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', 'X', 'X', 'X', 'X', 'X', ' ', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'X', ' ', 'X', ' ', 'X', ' ', ' ', ' ', 'E', ' '}
};

Point start, end;

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

Node* create_node(Point point, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->point = point;
    node->parent = parent;
    node->g = (parent) ? parent->g + 1 : 0; // cost from start to current
    node->h = heuristic(point, end); // heuristic estimate to goal
    node->f = node->g + node->h; // total cost
    return node;
}

bool is_valid(Point p) {
    return (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && grid[p.y][p.x] != OBSTACLE);
}

void print_path(Node* node) {
    if (node == NULL) return;
    print_path(node->parent);
    if (node->parent != NULL) // Avoid starting point printing
        printf("-> (%d, %d) ", node->point.x, node->point.y);
}

void free_nodes(Node** nodes, int count) {
    for (int i = 0; i < count; i++) {
        free(nodes[i]);
    }
}

void a_star() {
    Node* open_list[100]; // Temporary storage for open nodes
    int open_count = 0;
    Node* closed_list[100]; // Temporary storage for closed nodes
    int closed_count = 0;

    open_list[open_count++] = create_node(start, NULL);

    while (open_count > 0) {
        // Find node with lowest f value
        int lowest_index = 0;
        for (int i = 1; i < open_count; i++) {
            if (open_list[i]->f < open_list[lowest_index]->f) {
                lowest_index = i;
            }
        }

        Node* current = open_list[lowest_index];

        // Check if we have reached the end
        if (current->point.x == end.x && current->point.y == end.y) {
            print_path(current);
            printf("-> (%d, %d)\n", end.x, end.y);
            free_nodes(open_list, open_count);
            free_nodes(closed_list, closed_count);
            return;
        }

        // Move the current node to the closed list
        closed_list[closed_count++] = current;
        open_list[lowest_index] = open_list[--open_count];

        // Explore neighbors
        Point directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // Up, Right, Down, Left
        for (int i = 0; i < 4; i++) {
            Point neighbor = {current->point.x + directions[i].x, current->point.y + directions[i].y};

            // Check validity
            if (!is_valid(neighbor)) continue;

            bool in_closed = false;
            for (int j = 0; j < closed_count; j++) {
                if (closed_list[j]->point.x == neighbor.x && closed_list[j]->point.y == neighbor.y) {
                    in_closed = true;
                    break;
                }
            }
            if (in_closed) continue;

            Node* neighbor_node = create_node(neighbor, current);

            bool in_open = false;
            for (int j = 0; j < open_count; j++) {
                if (open_list[j]->point.x == neighbor_node->point.x && open_list[j]->point.y == neighbor_node->point.y) {
                    in_open = true;
                    if (open_list[j]->g > neighbor_node->g) { // Existing node with higher cost
                        open_list[j]->g = neighbor_node->g;
                        open_list[j]->f = neighbor_node->f;
                        open_list[j]->parent = current;
                    }
                    free(neighbor_node);
                    break;
                }
            }
            if (!in_open) {
                open_list[open_count++] = neighbor_node;
            }
        }
    }

    printf("No path found.\n");

    free_nodes(open_list, open_count);
    free_nodes(closed_list, closed_count);
}

int main() {
    start = (Point){0, 0}; // Starting point (0,0)
    end = (Point){8, 9};   // Ending point (8,9)

    grid[start.y][start.x] = START;
    grid[end.y][end.x] = END;

    printf("City Map:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }

    printf("Finding path from start S to end E...\n");
    a_star();

    return 0;
}