//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define GRID_SIZE 10
#define OBSTACLE '#'
#define PATH '.'
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *points;
    int size;
} Path;

char grid[GRID_SIZE][GRID_SIZE] = {
    {'.', '.', '.', '.', '#', '.', '.', '.', '.', '.', 'E'},
    {'.', '#', '#', '.', '#', '.', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '#', '.', '.', '.'},
    {'S', '#', '!', '#', '#', '#', '#', '.', '#', '.'},
    {'.', '#', '.', '.', '#', '.', '.', '.', '#', '.'},
    {'.', '#', '#', '!', '#', '#', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'#', '#', '#', '#', '#', '#', '#', '.', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '#', '.', '.', '.'},
    {'.', '#', '#', '#', '#', '#', '.', '#', '#', '#'}
};

bool is_valid_move(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && (grid[x][y] == PATH || grid[x][y] == END));
}

Path* find_path(Point start, Point end) {
    bool visited[GRID_SIZE][GRID_SIZE] = {false};
    Point queue[GRID_SIZE * GRID_SIZE];
    int front = 0, rear = 0;

    // Store paths for backtracking
    int came_from[GRID_SIZE][GRID_SIZE][2];
    memset(came_from, -1, sizeof(came_from));

    queue[rear++] = start;
    visited[start.x][start.y] = true;

    const int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };

    while (front < rear) {
        Point current = queue[front++];
        
        if (current.x == end.x && current.y == end.y) {
            Path *path = (Path *)malloc(sizeof(Path));
            path->size = 0;

            // Backtrack to find the path
            Point trace = current;
            while (trace.x != -1 && trace.y != -1) {
                path->size++;
                path->points = realloc(path->points, sizeof(Point) * path->size);
                path->points[path->size - 1] = trace;
                trace = (Point) {came_from[trace.x][trace.y][0], came_from[trace.x][trace.y][1]};
            }
            return path;
        }

        for (int i = 0; i < 4; i++) {
            int new_x = current.x + directions[i][0];
            int new_y = current.y + directions[i][1];

            if (is_valid_move(new_x, new_y) && !visited[new_x][new_y]) {
                visited[new_x][new_y] = true;
                queue[rear++] = (Point) {new_x, new_y};
                came_from[new_x][new_y][0] = current.x;
                came_from[new_x][new_y][1] = current.y;
            }
        }
    }

    return NULL; // No path found
}

void print_grid(Path *path) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == START) {
                printf("%c ", grid[i][j]);
            } else if (grid[i][j] == END) {
                printf("%c ", grid[i][j]);
            } else {
                bool part_of_path = false;
                for (int p = 0; p < path->size; p++) {
                    if (path->points[p].x == i && path->points[p].y == j) {
                        part_of_path = true;
                        break;
                    }
                }
                printf("%c ", part_of_path ? '*' : grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    Point start = {3, 0};
    Point end = {0, 9};

    Path *path = find_path(start, end);
    if (path) {
        print_grid(path);
        free(path->points);
        free(path);
    } else {
        printf("No path found from S to E.\n");
    }

    return 0;
}