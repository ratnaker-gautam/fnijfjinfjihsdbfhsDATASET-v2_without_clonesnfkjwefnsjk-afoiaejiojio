//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int size;
} NodeList;

typedef struct {
    Node pos;
    Node came_from;
    float g_cost;
    float h_cost;
    float f_cost;
} AStarNode;

float heuristic(Node a, Node b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y);
}

bool is_valid(Node node) {
    return node.x >= 0 && node.x < WIDTH && node.y >= 0 && node.y < HEIGHT;
}

bool is_in_list(NodeList *list, Node node) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

void add_to_list(NodeList *list, Node node) {
    if (!is_in_list(list, node)) {
        list->nodes[list->size++] = node;
    }
}

int get_index(NodeList *list, Node node) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return i;
        }
    }
    return -1;
}

void reconstruct_path(AStarNode *nodes, Node start, Node goal) {
    Node current = goal;
    printf("Path from (%d, %d) to (%d, %d):\n", start.x, start.y, goal.x, goal.y);
    while (current.x != start.x || current.y != start.y) {
        printf("(%d, %d) <- ", current.x, current.y);
        current = nodes[get_index((NodeList *)nodes, current)].came_from;
    }
    printf("(%d, %d)\n", start.x, start.y);
}

float calculate_g_cost(Node from, Node to) {
    return from.x == to.x || from.y == to.y ? 1.0f : 1.4f; // 1.4 for diagonal
}

void astar(Node start, Node goal) {
    NodeList open_set = {.size = 0};
    NodeList closed_set = {.size = 0};
    AStarNode nodes[MAX_NODES] = {0};

    add_to_list(&open_set, start);

    while (open_set.size > 0) {
        Node current = open_set.nodes[0];

        // Find node with lowest f_cost
        for (int i = 1; i < open_set.size; i++) {
            if (nodes[get_index(&open_set, open_set.nodes[i])].f_cost < 
                nodes[get_index(&open_set, current)].f_cost) {
                current = open_set.nodes[i];
            }
        }

        if (current.x == goal.x && current.y == goal.y) {
            reconstruct_path(nodes, start, goal);
            return;
        }

        // Move current to closed set
        add_to_list(&closed_set, current);
        open_set.size--;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                // Skip the current node itself
                if (dx == 0 && dy == 0) {
                    continue;
                }

                Node neighbor = {current.x + dx, current.y + dy};
                if (!is_valid(neighbor) || is_in_list(&closed_set, neighbor)) {
                    continue;
                }

                float tentative_g_cost = nodes[get_index(&closed_set, current)].g_cost + 
                                         calculate_g_cost(current, neighbor);

                if (!is_in_list(&open_set, neighbor)) {
                    add_to_list(&open_set, neighbor);
                } else if (tentative_g_cost >= nodes[get_index(&open_set, neighbor)].g_cost) {
                    continue;
                }

                nodes[get_index(&open_set, neighbor)].came_from = current;
                nodes[get_index(&open_set, neighbor)].g_cost = tentative_g_cost;
                nodes[get_index(&open_set, neighbor)].h_cost = heuristic(neighbor, goal);
                nodes[get_index(&open_set, neighbor)].f_cost = nodes[get_index(&open_set, neighbor)].g_cost + nodes[get_index(&open_set, neighbor)].h_cost;
            }
        }
    }

    printf("No path found from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
}

int main() {
    Node start = {0, 0};
    Node goal = {8, 9};

    printf("A* Pathfinding from (%d, %d) to (%d, %d)...\n", start.x, start.y, goal.x, goal.y);
    astar(start, goal);

    return 0;
}