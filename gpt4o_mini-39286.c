//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLES 15

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[WIDTH * HEIGHT];
    int count;
} Path;

typedef struct {
    int grid[HEIGHT][WIDTH];
    bool visited[HEIGHT][WIDTH];
} Grid;

Grid create_grid() {
    Grid g = {0};
    // Place obstacles randomly
    for (int i = 0; i < OBSTACLES; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (g.grid[y][x] == 0) {
            g.grid[y][x] = -1;  // -1 indicates an obstacle
        } else {
            i--;  // Retry if the cell is already occupied
        }
    }
    return g;
}

bool is_valid(Grid g, int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && g.grid[y][x] != -1);
}

void print_grid(Grid g, Node start, Node end) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (g.grid[i][j] == -1) {
                printf("X ");  // Obstacle
            } else if (i == start.y && j == start.x) {
                printf("S ");  // Start
            } else if (i == end.y && j == end.x) {
                printf("E ");  // End
            } else {
                printf(". ");  // Free space
            }
        }
        printf("\n");
    }
}

bool find_path(Grid g, Node start, Node end, Path *path) {
    if (start.x == end.x && start.y == end.y) {
        path->nodes[path->count++] = start;
        return true;
    }
    
    if (!is_valid(g, start.x, start.y) || g.visited[start.y][start.x]) {
        return false;
    }

    // Mark this node as visited
    g.visited[start.y][start.x] = true;
    path->nodes[path->count++] = start;

    // Check all four possible directions
    Node directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (int i = 0; i < 4; i++) {
        Node next = {start.x + directions[i].x, start.y + directions[i].y};
        if (find_path(g, next, end, path)) {
            return true;
        }
    }

    // Backtrack
    path->count--;
    g.visited[start.y][start.x] = false;
    return false;
}

int main() {
    srand(time(NULL));
    Grid g = create_grid();
    
    Node start = {0, 0};
    Node end = {WIDTH - 1, HEIGHT - 1};
    g.grid[end.y][end.x] = 0;  // Ensure the end point is free
    
    printf("Generated Grid:\n");
    print_grid(g, start, end);

    Path path = {.count = 0};
    if (find_path(g, start, end, &path)) {
        printf("Path found:\n");
        for (int i = 0; i < path.count; i++) {
            printf("(%d, %d) ", path.nodes[i].x, path.nodes[i].y);
        }
        printf("\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}