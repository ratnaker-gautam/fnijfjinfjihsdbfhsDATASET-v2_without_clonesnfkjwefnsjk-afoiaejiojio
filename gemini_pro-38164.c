//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define SIZE 10
#define START 0
#define GOAL 99

typedef struct {
    int x;
    int y;
    int g;
    int h;
    int f;
} Node;

Node nodes[SIZE][SIZE];
int closed[SIZE][SIZE];

void init_nodes() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            nodes[i][j].x = i;
            nodes[i][j].y = j;
            nodes[i][j].g = INT_MAX;
            nodes[i][j].h = 0;
            nodes[i][j].f = INT_MAX;
            closed[i][j] = 0;
        }
    }
}

int heuristic(Node n) {
    return abs(n.x - GOAL % SIZE) + abs(n.y - GOAL / SIZE);
}

int calculate_f(Node n) {
    return n.g + n.h;
}

int is_valid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

int is_closed(int x, int y) {
    return closed[x][y];
}

int is_goal(Node n) {
    return n.x == GOAL % SIZE && n.y == GOAL / SIZE;
}

void reconstruct_path(Node n) {
    while (n.x != START % SIZE || n.y != START / SIZE) {
        printf("(%d, %d)\n", n.x, n.y);
        int x = n.x - (n.x - nodes[n.x - 1][n.y].x) / abs(n.x - nodes[n.x - 1][n.y].x);
        int y = n.y - (n.y - nodes[n.x][n.y - 1].y) / abs(n.y - nodes[n.x][n.y - 1].y);
        n = nodes[x][y];
    }
    printf("(%d, %d)\n", START % SIZE, START / SIZE);
}

void a_star() {
    init_nodes();

    nodes[START % SIZE][START / SIZE].g = 0;
    nodes[START % SIZE][START / SIZE].f = heuristic(nodes[START % SIZE][START / SIZE]);

    Node* open_set = malloc(sizeof(Node) * SIZE * SIZE);
    int open_size = 1;
    open_set[0] = nodes[START % SIZE][START / SIZE];

    while (open_size > 0) {
        int min_f = INT_MAX;
        int min_index = -1;

        for (int i = 0; i < open_size; i++) {
            if (open_set[i].f < min_f) {
                min_f = open_set[i].f;
                min_index = i;
            }
        }

        Node n = open_set[min_index];
        closed[n.x][n.y] = 1;

        if (is_goal(n)) {
            reconstruct_path(n);
            return;
        }

        open_set[min_index] = open_set[open_size - 1];
        open_size--;

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int x = n.x + i;
                int y = n.y + j;

                if (is_valid(x, y) && !is_closed(x, y)) {
                    int g = n.g + 1;
                    int h = heuristic(nodes[x][y]);
                    int f = calculate_f(nodes[x][y]);

                    if (f < nodes[x][y].f) {
                        nodes[x][y].g = g;
                        nodes[x][y].h = h;
                        nodes[x][y].f = f;
                        open_set[open_size] = nodes[x][y];
                        open_size++;
                    }
                }
            }
        }
    }
}

int main() {
    a_star();
    return 0;
}