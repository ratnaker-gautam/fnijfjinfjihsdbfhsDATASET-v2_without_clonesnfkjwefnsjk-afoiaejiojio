//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define S 1

typedef struct {
    int x;
    int y;
    int dir;
} Point;

int maze[N][N] = {
    {0, 0, 0, 0, 0},
    {0, 0, 1, 1, 0},
    {0, 0, 0, 0, 0},
    {0, 1, 1, 0, 0},
    {0, 0, 0, 0, 0}
};

int visited[N][N];

Point path[N * N];

int path_len;

void print_path() {
    for (int i = 0; i < path_len; i++) {
        printf("(%d, %d)\n", path[i].x, path[i].y);
    }
}

int is_valid(int x, int y) {
    return x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == S;
}

int is_visited(int x, int y) {
    return visited[x][y] == 1;
}

int can_go(Point p) {
    int x = p.x;
    int y = p.y;
    int dir = p.dir;
    switch (dir) {
        case 0:  // up
            return is_valid(x - 1, y) && !is_visited(x - 1, y);
        case 1:  // right
            return is_valid(x, y + 1) && !is_visited(x, y + 1);
        case 2:  // down
            return is_valid(x + 1, y) && !is_visited(x + 1, y);
        case 3:  // left
            return is_valid(x, y - 1) && !is_visited(x, y - 1);
    }
    return 0;
}

void add_to_path(Point p) {
    path[path_len++] = p;
    visited[p.x][p.y] = 1;
}

int find_path(Point p) {
    if (p.x == N - 1 && p.y == N - 1) {
        print_path();
        return 1;
    }
    for (int i = 0; i < 4; i++) {
        p.dir = i;
        if (can_go(p)) {
            add_to_path(p);
            if (find_path(p)) {
                return 1;
            }
            visited[p.x][p.y] = 0;
            path_len--;
        }
    }
    return 0;
}

int main() {
    Point start = {0, 0, 0};
    if (find_path(start)) {
        printf("Path found\n");
    } else {
        printf("No path found\n");
    }
    return 0;
}