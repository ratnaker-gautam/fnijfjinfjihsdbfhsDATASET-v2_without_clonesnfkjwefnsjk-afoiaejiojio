//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: surprised
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_PATH (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;
    int g, h, f;
    bool open;
    bool closed;
} Node;

Node nodes[WIDTH][HEIGHT];
bool grid[WIDTH][HEIGHT] = {
    {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
    {0, 1, 1, 0, 1, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
    {0, 1, 1, 1, 1, 1, 1, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 1, 1, 1},
    {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 1, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool is_valid(Point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && grid[p.x][p.y] == 0;
}

void retrace_path(Point start, Point end) {
    Point p = end;
    while (p.x != start.x || p.y != start.y) {
        printf("(%d, %d) <- ", p.x, p.y);
        p = nodes[p.x][p.y].parent;
    }
    printf("(%d, %d)\n", start.x, start.y);
}

void a_star(Point start, Point end) {
    for (int i = 0; i < WIDTH; i++)
        for (int j = 0; j < HEIGHT; j++) {
            nodes[i][j].g = INFINITY;
            nodes[i][j].h = 0;
            nodes[i][j].f = INFINITY;
            nodes[i][j].open = false;
            nodes[i][j].closed = false;
        }

    nodes[start.x][start.y].g = 0;
    nodes[start.x][start.y].h = heuristic(start, end);
    nodes[start.x][start.y].f = nodes[start.x][start.y].h;
    nodes[start.x][start.y].open = true;

    Point directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

    while (true) {
        Point current = {-1, -1};
        int lowest_f = INFINITY;

        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (nodes[i][j].open && nodes[i][j].f < lowest_f) {
                    lowest_f = nodes[i][j].f;
                    current = (Point){i, j};
                }
            }
        }

        if (current.x == -1 && current.y == -1) {
            printf("No path found!\n");
            return;
        }

        if (current.x == end.x && current.y == end.y) {
            printf("Path found: ");
            retrace_path(start, end);
            return;
        }

        nodes[current.x][current.y].open = false;
        nodes[current.x][current.y].closed = true;

        for (int d = 0; d < 4; d++) {
            Point neighbor = {current.x + directions[d].x, current.y + directions[d].y};

            if (!is_valid(neighbor) || nodes[neighbor.x][neighbor.y].closed)
                continue;

            int tentative_g = nodes[current.x][current.y].g + 1;

            if (!nodes[neighbor.x][neighbor.y].open || tentative_g < nodes[neighbor.x][neighbor.y].g) {
                nodes[neighbor.x][neighbor.y].g = tentative_g;
                nodes[neighbor.x][neighbor.y].h = heuristic(neighbor, end);
                nodes[neighbor.x][neighbor.y].f = nodes[neighbor.x][neighbor.y].g + nodes[neighbor.x][neighbor.y].h;
                nodes[neighbor.x][neighbor.y].parent = current;
                nodes[neighbor.x][neighbor.y].open = true;
            }
        }
    }
}

int main() {
    Point start = {0, 0}; // Starting point
    Point end = {9, 9};   // End point

    a_star(start, end);

    return 0;
}