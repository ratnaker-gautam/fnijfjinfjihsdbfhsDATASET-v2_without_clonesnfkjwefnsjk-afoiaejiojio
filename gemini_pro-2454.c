//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Cryptic
#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>
#include<limits.h>
#include<string.h>

typedef struct Node Node;
struct Node {
    int x;
    int y;
    int dist;
    Node *came_from;
};

static int x, y;
static Node *grid[100][100];

Node *find_start_node(void) {
    for (int i = 0; i < y; ++i) {
        for (int j = 0; j < x; ++j) {
            if (grid[i][j]->dist == 0) {
                return grid[i][j];
            }
        }
    }
    return NULL;
}

Node *find_end_node(void) {
    for (int i = 0; i < y; ++i) {
        for (int j = 0; j < x; ++j) {
            if (grid[i][j]->dist == 2) {
                return grid[i][j];
            }
        }
    }
    return NULL;
}

bool check_node_is_valid(int x, int y) {
    return x >= 0 && x < y &&grid[x][y]->dist != 1;
}

bool compare_nodes(const void *a, const void *b) {
    Node *na = *(Node **)a;
    Node *nb = *(Node **)b;
    return na->dist < nb->dist;
}

Node *a_star(int x1, int y1, int x2, int y2) {
    for (int i = 0; i < y; ++i) {
        for (int j = 0; j < x; ++j) {
            grid[i][j]->dist = INT_MAX;
            grid[i][j]->came_from = NULL;
        }
    }

    Node *start = &grid[x1][y1];
    Node *end = &grid[x2][y2];

    start->dist = 0;

    Node *open_set[1000];
    int open_set_size = 0;

    open_set[open_set_size++] = start;

    while (open_set_size > 0) {
        Node *current = open_set[0];

        for (int i = 1; i < open_set_size; ++i) {
            if (open_set[i]->dist < current->dist) {
                current = open_set[i];
            }
        }

        if (current == end) {
            return end;
        }

        open_set[current - start] = open_set[open_set_size - 1];
        open_set_size--;

        int cx = current->x;
        int cy = current->y;

        if (check_node_is_valid(cx - 1, cy)) {
            Node *neighbor = &grid[cx - 1][cy];
            
            int total_dist = current->dist + 1;

            if (total_dist < neighbor->dist) {
                neighbor->dist = total_dist;
                neighbor->came_from = current;
                open_set[open_set_size++] = neighbor;
            }
        }

        if (check_node_is_valid(cx + 1, cy)) {
            Node *neighbor = &grid[cx + 1][cy];
            
            int total_dist = current->dist + 1;

            if (total_dist < neighbor->dist) {
                neighbor->dist = total_dist;
                neighbor->came_from = current;
                open_set[open_set_size++] = neighbor;
            }
        }

        if (check_node_is_valid(cx, cy - 1)) {
            Node *neighbor = &grid[cx][cy - 1];
            
            int total_dist = current->dist + 1;

            if (total_dist < neighbor->dist) {
                neighbor->dist = total_dist;
                neighbor->came_from = current;
                open_set[open_set_size++] = neighbor;
            }
        }

        if (check_node_is_valid(cx, cy + 1)) {
            Node *neighbor = &grid[cx][cy + 1];
            
            int total_dist = current->dist + 1;

            if (total_dist < neighbor->dist) {
                neighbor->dist = total_dist;
                neighbor->came_from = current;
                open_set[open_set_size++] = neighbor;
            }
        }
    }

    return NULL;
}

void print_path(Node *node) {
    if (node == NULL) {
        return;
    }

    print_path(node->came_from);
    printf("(%d, %d)\n", node->x, node->y);
}

int main(void) {
    scanf("%d %d", &x, &y);

    for (int i = 0; i < y; ++i) {
        for (int j = 0; j < x; ++j) {
            int dist;
            scanf("%d", &dist);
            grid[i][j] = malloc(sizeof(Node));
            grid[i][j]->x = i;
            grid[i][j]->y = j;
            grid[i][j]->dist = dist;
        }
    }

    int x1, y1, x2, y2;
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    Node *end = a_star(x1, y1, x2, y2);

    if (end) {
        printf("Path found:\n");
        print_path(end);
    } else {
        printf("No path found.\n");
    }

    for (int i = 0; i < y; ++i) {
        for (int j = 0; j < x; ++j) {
            free(grid[i][j]);
        }
    }

    return 0;
}