//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define START_X 0
#define START_Y 0
#define END_X 99
#define END_Y 99

typedef struct {
    int x;
    int y;
    int g_score;
    int f_score;
    struct Node *parent;
} Node;

Node *nodes[MAX_WIDTH][MAX_HEIGHT];
int width, height;
int start_x, start_y, end_x, end_y;

int heuristic(Node *node) {
    return abs(node->x - end_x) + abs(node->y - end_y);
}

int compare(const void *a, const void *b) {
    Node *node_a = (Node *)a;
    Node *node_b = (Node *)b;
    return node_a->f_score - node_b->f_score;
}

int is_valid(int x, int y) {
    return x >= 0 && x < width && y >= 0 && y < height && nodes[x][y] != NULL;
}

int is_open(Node *node) {
    return node->f_score != INT_MAX;
}

int is_closed(Node *node) {
    return node->f_score == INT_MAX;
}

void add_to_open(Node *node) {
    nodes[node->x][node->y] = node;
}

Node *get_from_open(Node *node) {
    return nodes[node->x][node->y];
}

void remove_from_open(Node *node) {
    nodes[node->x][node->y] = NULL;
}

void add_to_closed(Node *node) {
    node->f_score = INT_MAX;
}

Node *get_from_closed(Node *node) {
    return nodes[node->x][node->y];
}

void remove_from_closed(Node *node) {
    node->f_score = 0;
}

Node *get_best_open_node() {
    Node *best_node = NULL;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            Node *node = nodes[i][j];
            if (is_open(node) && (best_node == NULL || node->f_score < best_node->f_score)) {
                best_node = node;
            }
        }
    }
    return best_node;
}

void reconstruct_path(Node *node) {
    while (node != NULL) {
        printf("(%d, %d)\n", node->x, node->y);
        node = node->parent;
    }
}

void find_path() {
    Node *open_list = NULL;
    Node *closed_list = NULL;
    Node *start_node = malloc(sizeof(Node));
    start_node->x = start_x;
    start_node->y = start_y;
    start_node->g_score = 0;
    start_node->f_score = heuristic(start_node);
    start_node->parent = NULL;
    add_to_open(start_node);

    while (open_list != NULL) {
        Node *current_node = get_best_open_node();
        if (current_node == NULL) {
            break;
        }
        remove_from_open(current_node);
        add_to_closed(current_node);

        if (current_node->x == end_x && current_node->y == end_y) {
            reconstruct_path(current_node);
            return;
        }

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                int next_x = current_node->x + i;
                int next_y = current_node->y + j;
                if (is_valid(next_x, next_y)) {
                    Node *next_node = get_from_open(nodes[next_x][next_y]);
                    if (next_node == NULL) {
                        next_node = malloc(sizeof(Node));
                        next_node->x = next_x;
                        next_node->y = next_y;
                        next_node->g_score = INT_MAX;
                        next_node->f_score = INT_MAX;
                        next_node->parent = NULL;
                    }
                    int tentative_g_score = current_node->g_score + 1;
                    if (tentative_g_score < next_node->g_score) {
                        next_node->g_score = tentative_g_score;
                        next_node->f_score = next_node->g_score + heuristic(next_node);
                        next_node->parent = current_node;
                        if (is_closed(next_node)) {
                            remove_from_closed(next_node);
                        }
                        add_to_open(next_node);
                    }
                }
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    width = 10;
    height = 10;
    start_x = 0;
    start_y = 0;
    end_x = 9;
    end_y = 9;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            nodes[i][j] = NULL;
        }
    }
    find_path();
    return 0;
}