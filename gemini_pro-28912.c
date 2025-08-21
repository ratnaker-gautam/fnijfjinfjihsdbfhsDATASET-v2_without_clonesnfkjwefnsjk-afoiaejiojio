//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 100

typedef struct {
    int x, y;
} point;

typedef struct {
    point point;
    int g, h, f;
} node;

int grid[N][N];
node open[N*N];
int open_size;
node closed[N*N];
int closed_size;
point start, goal;

int abs(int x) {
    return x < 0 ? -x : x;
}

int heuristic(point a, point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void add_to_open(node n) {
    if (open_size >= N*N) {
        printf("Error: Open list is full.\n");
        return;
    }
    for (int i = 0; i < open_size; i++) {
        if (open[i].point.x == n.point.x && open[i].point.y == n.point.y) {
            if (open[i].f > n.f) {
                open[i] = n;
            }
            return;
        }
    }
    open[open_size++] = n;
}

void remove_from_open(node n) {
    for (int i = 0; i < open_size; i++) {
        if (open[i].point.x == n.point.x && open[i].point.y == n.point.y) {
            open[i] = open[--open_size];
            return;
        }
    }
}

void add_to_closed(node n) {
    if (closed_size >= N*N) {
        printf("Error: Closed list is full.\n");
        return;
    }
    closed[closed_size++] = n;
}

node get_best_node() {
    node best_node;
    best_node.f = INT_MAX;
    for (int i = 0; i < open_size; i++) {
        if (open[i].f < best_node.f) {
            best_node = open[i];
        }
    }
    return best_node;
}

bool is_in_grid(point p) {
    return p.x >= 0 && p.x < N && p.y >= 0 && p.y < N;
}

bool is_walkable(point p) {
    return grid[p.x][p.y] == 0;
}

bool is_goal(point p) {
    return p.x == goal.x && p.y == goal.y;
}

void reconstruct_path(node n) {
    while (!(n.point.x == start.x && n.point.y == start.y)) {
        printf("(%d, %d)\n", n.point.x, n.point.y);
        for (int i = 0; i < closed_size; i++) {
            if (closed[i].point.x == n.point.x && closed[i].point.y == n.point.y) {
                n = closed[i];
                break;
            }
        }
    }
}

void a_star() {
    node current_node;
    current_node.point = start;
    current_node.g = 0;
    current_node.h = heuristic(current_node.point, goal);
    current_node.f = current_node.g + current_node.h;
    add_to_open(current_node);
    while (open_size > 0) {
        current_node = get_best_node();
        remove_from_open(current_node);
        add_to_closed(current_node);
        if (is_goal(current_node.point)) {
            reconstruct_path(current_node);
            return;
        }
        point neighbors[4] = {{current_node.point.x, current_node.point.y + 1},
                              {current_node.point.x, current_node.point.y - 1},
                              {current_node.point.x + 1, current_node.point.y},
                              {current_node.point.x - 1, current_node.point.y}};
        for (int i = 0; i < 4; i++) {
            point neighbor = neighbors[i];
            if (!is_in_grid(neighbor) || !is_walkable(neighbor)) {
                continue;
            }
            int g = current_node.g + 1;
            int h = heuristic(neighbor, goal);
            int f = g + h;
            node neighbor_node;
            neighbor_node.point = neighbor;
            neighbor_node.g = g;
            neighbor_node.h = h;
            neighbor_node.f = f;
            add_to_open(neighbor_node);
        }
    }
    printf("No path found.\n");
}

int main() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
    start.x = 0;
    start.y = 0;
    goal.x = N-1;
    goal.y = N-1;
    a_star();
    return 0;
}