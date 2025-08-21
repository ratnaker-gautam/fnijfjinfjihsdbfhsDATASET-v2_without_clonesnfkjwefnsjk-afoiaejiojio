//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10
#define OBSTACLE_COUNT 10
#define INF 999999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *points;
    int size;
} Path;

typedef struct {
    bool walkable;
    int g_cost; // Cost to reach this node
    int h_cost; // Estimate cost to end node
    int f_cost; // Total cost
    Point parent; // Parent node
} Node;

Node grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].walkable = true; // Initially all nodes are walkable
            grid[i][j].g_cost = INF;
            grid[i][j].h_cost = INF;
            grid[i][j].f_cost = INF;
            grid[i][j].parent.x = -1; // No parent yet
            grid[i][j].parent.y = -1; // No parent yet
        }
    }
}

void add_obstacles() {
    for (int i = 0; i < OBSTACLE_COUNT; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        grid[x][y].walkable = false; // Mark the position as an obstacle
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

bool is_valid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y].walkable);
}

Path reconstruct_path(Point start, Point end) {
    Path path;
    path.points = (Point*)malloc(sizeof(Point) * GRID_SIZE * GRID_SIZE);
    path.size = 0;
    Point current = end;

    while (current.x != -1 && current.y != -1) {
        path.points[path.size++] = current;
        current = grid[current.x][current.y].parent;
    }

    // Reverse the path to start from the beginning
    for (int i = 0; i < path.size / 2; i++) {
        Point tmp = path.points[i];
        path.points[i] = path.points[path.size - 1 - i];
        path.points[path.size - 1 - i] = tmp;
    }

    return path;
}

Path a_star(Point start, Point end) {
    bool closed_set[GRID_SIZE][GRID_SIZE] = {false};
    Node open_set[GRID_SIZE * GRID_SIZE];
    int open_set_size = 0;

    grid[start.x][start.y].g_cost = 0;
    grid[start.x][start.y].h_cost = heuristic(start, end);
    grid[start.x][start.y].f_cost = grid[start.x][start.y].h_cost;

    open_set[open_set_size++] = grid[start.x][start.y];

    while (open_set_size > 0) {
        // Find the node with the lowest f_cost
        int lowest_f_index = 0;
        for (int i = 1; i < open_set_size; i++) {
            if (open_set[i].f_cost < open_set[lowest_f_index].f_cost) {
                lowest_f_index = i;
            }
        }

        Node current = open_set[lowest_f_index];
        Point current_pos = {current.parent.x, current.parent.y};

        if (current_pos.x == end.x && current_pos.y == end.y) {
            return reconstruct_path(start, end);
        }

        // Remove current node from open_set
        open_set[lowest_f_index] = open_set[--open_set_size];
        closed_set[current_pos.x][current_pos.y] = true;

        // Check neighbours
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0 && dy == 0) || (abs(dx) == abs(dy))) continue; // Skip current and diagonal

                int nx = current_pos.x + dx;
                int ny = current_pos.y + dy;

                if (is_valid(nx, ny) && !closed_set[nx][ny]) {
                    int tentative_g_cost = current.g_cost + 1;
                    if (tentative_g_cost < grid[nx][ny].g_cost) {
                        grid[nx][ny].g_cost = tentative_g_cost;
                        grid[nx][ny].h_cost = heuristic((Point){nx, ny}, end);
                        grid[nx][ny].f_cost = grid[nx][ny].g_cost + grid[nx][ny].h_cost;
                        grid[nx][ny].parent = current_pos;

                        // Add to open_set if not already present
                        bool already_in_open = false;
                        for (int i = 0; i < open_set_size; i++) {
                            if (open_set[i].parent.x == nx && open_set[i].parent.y == ny) {
                                already_in_open = true;
                                break;
                            }
                        }

                        if (!already_in_open) {
                            open_set[open_set_size++] = grid[nx][ny];
                        }
                    }
                }
            }
        }
    }

    Path empty_path;
    empty_path.size = 0;
    empty_path.points = NULL;
    return empty_path; // Return empty path if no path found
}

void print_path(Path path) {
    if (path.size == 0) {
        printf("No path found!\n");
        return;
    }
    printf("Path found:\n");
    for (int i = 0; i < path.size; i++) {
        printf("(%d, %d) ", path.points[i].x, path.points[i].y);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random obstacle placement
    init_grid();
    add_obstacles();

    Point start = {0, 0}; // Starting point
    Point end = {9, 9};   // End point

    printf("Start Point: (%d, %d)\n", start.x, start.y);
    printf("End Point: (%d, %d)\n", end.x, end.y);

    Path path = a_star(start, end);
    print_path(path);

    // Clean up
    free(path.points);
    return 0;
}