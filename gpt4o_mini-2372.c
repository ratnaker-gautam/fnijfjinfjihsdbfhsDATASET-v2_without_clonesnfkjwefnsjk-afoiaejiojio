//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int count;
} NodeList;

typedef struct {
    Node coord;
    float g_cost;
    float h_cost;
    float f_cost;
    Node parent;
} AStarNode;

float heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void push(NodeList *list, Node node) {
    list->nodes[list->count++] = node;
}

bool contains(NodeList *list, Node node) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

AStarNode create_node(Node coord, float g, float h, Node parent) {
    AStarNode a_star_node;
    a_star_node.coord = coord;
    a_star_node.g_cost = g;
    a_star_node.h_cost = h;
    a_star_node.f_cost = g + h;
    a_star_node.parent = parent;
    return a_star_node;
}

bool is_valid(Node node) {
    return (node.x >= 0 && node.x < WIDTH && node.y >= 0 && node.y < HEIGHT);
}

void print_path(Node *path, int length) {
    for (int i = length - 1; i >= 0; i--) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

void a_star(Node start, Node goal) {
    AStarNode a_star_nodes[MAX_NODES];
    NodeList open_list = {.count = 0};
    NodeList closed_list = {.count = 0};
    Node path[MAX_NODES];
    int path_length = 0;

    push(&open_list, start);

    while (open_list.count > 0) {
        Node current = open_list.nodes[0];
        for (int i = 1; i < open_list.count; i++) {
            Node a = open_list.nodes[i];
            AStarNode current_node = a_star_nodes[current.y * WIDTH + current.x];
            AStarNode a_node = a_star_nodes[a.y * WIDTH + a.x];
            if (a_node.f_cost < current_node.f_cost) {
                current = a;
            }
        }

        if (current.x == goal.x && current.y == goal.y) {
            Node node = current;
            while (node.x != start.x || node.y != start.y) {
                path[path_length++] = node;
                node = a_star_nodes[node.y * WIDTH + node.x].parent;
            }
            path[path_length++] = start;
            print_path(path, path_length);
            return;
        }

        open_list.count--;
        closed_list.nodes[closed_list.count++] = current;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy)) continue; // Skip diagonal movement
                Node neighbor = {current.x + dx, current.y + dy};

                if (!is_valid(neighbor) || contains(&closed_list, neighbor))
                    continue;

                float g_cost = (current.x == neighbor.x || current.y == neighbor.y) ? 1.0f : 1.414f; // Diagonal distance
                float h_cost = heuristic(neighbor, goal);
                AStarNode neighbor_node = create_node(neighbor, g_cost, h_cost, current);
                
                if (!contains(&open_list, neighbor) || neighbor_node.f_cost < a_star_nodes[neighbor.y * WIDTH + neighbor.x].f_cost) {
                    a_star_nodes[neighbor.y * WIDTH + neighbor.x] = neighbor_node;
                    if (!contains(&open_list, neighbor)) {
                        push(&open_list, neighbor);
                    }
                }
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    Node start = {0, 0};
    Node goal = {7, 5};

    printf("Finding path from (%d, %d) to (%d, %d):\n", start.x, start.y, goal.x, goal.y);
    a_star(start, goal);

    return 0;
}