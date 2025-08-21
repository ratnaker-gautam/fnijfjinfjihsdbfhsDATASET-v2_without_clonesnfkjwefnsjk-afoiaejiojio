//Code Llama-13B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100

struct node {
    int x;
    int y;
    int g;
    int h;
    int f;
    struct node *parent;
};

struct node nodes[MAX_NODES];

int node_count = 0;

struct node *get_node(int x, int y) {
    for (int i = 0; i < node_count; i++) {
        if (nodes[i].x == x && nodes[i].y == y) {
            return &nodes[i];
        }
    }
    return NULL;
}

void add_node(int x, int y, int g, int h) {
    if (node_count >= MAX_NODES) {
        printf("ERROR: Maximum number of nodes reached!\n");
        return;
    }
    struct node *new_node = &nodes[node_count++];
    new_node->x = x;
    new_node->y = y;
    new_node->g = g;
    new_node->h = h;
    new_node->f = g + h;
    new_node->parent = NULL;
}

void update_node(int x, int y, int g, int h) {
    struct node *node = get_node(x, y);
    if (node != NULL) {
        node->g = g;
        node->h = h;
        node->f = g + h;
        node->parent = NULL;
    }
}

void remove_node(int x, int y) {
    struct node *node = get_node(x, y);
    if (node != NULL) {
        node->g = 0;
        node->h = 0;
        node->f = 0;
        node->parent = NULL;
    }
}

struct node *get_lowest_f_node() {
    struct node *lowest_f_node = NULL;
    for (int i = 0; i < node_count; i++) {
        if (lowest_f_node == NULL || lowest_f_node->f > nodes[i].f) {
            lowest_f_node = &nodes[i];
        }
    }
    return lowest_f_node;
}

void a_star_search(int start_x, int start_y, int goal_x, int goal_y) {
    add_node(start_x, start_y, 0, abs(start_x - goal_x) + abs(start_y - goal_y));
    struct node *current_node = get_lowest_f_node();
    while (current_node != NULL) {
        if (current_node->x == goal_x && current_node->y == goal_y) {
            printf("Found goal node!\n");
            struct node *temp_node = current_node;
            while (temp_node != NULL) {
                printf("(%d, %d) -> ", temp_node->x, temp_node->y);
                temp_node = temp_node->parent;
            }
            printf("\n");
            return;
        }
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                int new_x = current_node->x + i;
                int new_y = current_node->y + j;
                if (get_node(new_x, new_y) == NULL) {
                    add_node(new_x, new_y, current_node->g + 1, abs(new_x - goal_x) + abs(new_y - goal_y));
                    struct node *new_node = get_node(new_x, new_y);
                    new_node->parent = current_node;
                } else {
                    update_node(new_x, new_y, current_node->g + 1, abs(new_x - goal_x) + abs(new_y - goal_y));
                }
            }
        }
        remove_node(current_node->x, current_node->y);
        current_node = get_lowest_f_node();
    }
    printf("No path found!\n");
}

int main() {
    a_star_search(0, 0, 5, 5);
    return 0;
}