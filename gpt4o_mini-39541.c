//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *points;
    int size;
} Path;

char grid[HEIGHT][WIDTH] = {
    {'S', '.', '.', '.', '#', '.', '.', '.', '.', '.', 'F'},
    {'.', '#', '.', '#', '#', '.', '#', '#', '#', '#'},
    {'.', '#', '.', '.', '.', '.', '.', '#', '.', '.'},
    {'#', '#', '#', '#', '#', '.', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '#', '.', '.', '.', '.', '.'},
    {'.', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

double heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

bool is_valid(Point p) {
    return (p.x >= 0 && p.x < HEIGHT && p.y >= 0 && p.y < WIDTH && grid[p.x][p.y] != '#');
}

Path find_path(Point start, Point end) {
    Path path;
    path.points = malloc(MAX * sizeof(Point));
    path.size = 0;

    Point open_set[MAX];
    int g_score[HEIGHT][WIDTH] = { [0 ... HEIGHT-1][0 ... WIDTH-1] = MAX };
    bool closed_set[HEIGHT][WIDTH] = { false };
    int open_set_size = 0;

    int start_g_score = 0;
    g_score[start.x][start.y] = start_g_score;
    open_set[open_set_size++] = start;

    while(open_set_size > 0) {
        Point current = open_set[0];
        for (int i = 1; i < open_set_size; i++) {
            if (g_score[open_set[i].x][open_set[i].y] < g_score[current.x][current.y]) {
                current = open_set[i];
            }
        }

        if (current.x == end.x && current.y == end.y) {
            path.points[path.size++] = current;
            break;
        }

        for (int i = 0; i < open_set_size; i++) {
            if (open_set[i].x == current.x && open_set[i].y == current.y) {
                open_set[i] = open_set[--open_set_size];
                break;
            }
        }

        closed_set[current.x][current.y] = true;
        path.points[path.size++] = current;

        Point neighbors[4] = { {current.x-1, current.y}, {current.x+1, current.y}, 
                                {current.x, current.y-1}, {current.x, current.y+1} };
        
        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (is_valid(neighbor) && !closed_set[neighbor.x][neighbor.y]) {
                int tentative_g_score = g_score[current.x][current.y] + 1;
                if (tentative_g_score < g_score[neighbor.x][neighbor.y]) {
                    g_score[neighbor.x][neighbor.y] = tentative_g_score;
                    open_set[open_set_size++] = neighbor;
                }
            }
        }
    }

    return path;
}

void print_path(Path path) {
    for (int i = 0; i < path.size; i++) {
        grid[path.points[i].x][path.points[i].y] = '*'; // Visual representation of path
    }
}

void display_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Point start = {0, 0}; // Start position 'S'
    Point end = {0, 9}; // End position 'F'

    printf("Initial Grid:\n");
    display_grid();

    Path path = find_path(start, end);

    printf("\nPath Found:\n");
    print_path(path);
    display_grid();

    free(path.points);
    return 0;
}