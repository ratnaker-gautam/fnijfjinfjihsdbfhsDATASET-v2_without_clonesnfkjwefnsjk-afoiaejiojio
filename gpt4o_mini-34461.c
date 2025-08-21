//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define INF INT_MAX
#define UNVISITED 0
#define VISITED 1

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int distance;
} Node;

int grid[HEIGHT][WIDTH] = {
    {0, 1, 0, 0, 0, 2, 0, 1, 0, 0},
    {0, 1, 0, 1, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {1, 1, 1, 1, 0, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 2, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 2, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 0, 0, 1, 1, 1, 1, 1, 0}
};

int visited[HEIGHT][WIDTH];

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            char ch;
            switch(grid[i][j]) {
                case 0: ch = '.'; break;  // Open path
                case 1: ch = '#'; break;  // Wall
                case 2: ch = 'X'; break;  // Starting point
                default: ch = '?'; break;
            }
            printf("%c ", ch);
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != 1);
}

void surreal_pathfinding(Point start, Point end) {
    Node queue[WIDTH * HEIGHT];
    int front = 0, back = 0;

    // Initialize the queue with the starting point
    visited[start.y][start.x] = VISITED;
    queue[back++] = (Node){ start, 0 };

    while (front < back) {
        Node current = queue[front++];
        
        // Check if we reached the end
        if (current.pos.x == end.x && current.pos.y == end.y) {
            printf("Path found with surreal wonder: distance = %d\n", current.distance);
            return;
        }

        // Surreal directions of movement
        Point directions[] = {
            {0, 1},   // Down
            {1, 0},   // Right
            {0, -1},  // Up
            {-1, 0},  // Left
            {1, 1},   // Down-Right
            {-1, -1}, // Up-Left
            {-1, 1},  // Up-Right
            {1, -1}   // Down-Left
        };

        for (int i = 0; i < 8; i++) {
            int new_x = current.pos.x + directions[i].x;
            int new_y = current.pos.y + directions[i].y;

            if (is_valid(new_x, new_y) && visited[new_y][new_x] == UNVISITED) {
                visited[new_y][new_x] = VISITED;
                queue[back++] = (Node){ {new_x, new_y}, current.distance + 1 };
            }
        }
    }

    printf("In the labyrinth of dreams, no path could be found.\n");
}

int main() {
    Point start = {1, 0};
    Point end = {8, 4};

    printf("Grid of Surreal Paths:\n");
    print_grid();

    memset(visited, UNVISITED, sizeof(visited));

    surreal_pathfinding(start, end);

    return 0;
}