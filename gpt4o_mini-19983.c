//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct Node {
    Point point;
    int g_cost;
    int h_cost;
    int f_cost;
    struct Node* parent;
    bool is_obstacle;
    bool open;
    bool closed;
} Node;

Node grid[HEIGHT][WIDTH];
Point start, end;

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].point = (Point){x, y};
            grid[y][x].g_cost = 0;
            grid[y][x].h_cost = 0;
            grid[y][x].f_cost = 0;
            grid[y][x].parent = NULL;
            grid[y][x].is_obstacle = false;
            grid[y][x].open = false;
            grid[y][x].closed = false;
        }
    }
}

void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x].is_obstacle) {
                printf(" # ");
            } else if (grid[y][x].point.x == start.x && grid[y][x].point.y == start.y) {
                printf(" S ");
            } else if (grid[y][x].point.x == end.x && grid[y][x].point.y == end.y) {
                printf(" E ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

bool is_valid(Point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && !grid[p.y][p.x].is_obstacle;
}

void a_star() {
    Node* open_set[WIDTH * HEIGHT];
    int open_set_size = 0;

    Node* start_node = &grid[start.y][start.x];
    start_node->open = true;
    start_node->g_cost = 0;
    start_node->h_cost = heuristic(start, end);
    start_node->f_cost = start_node->g_cost + start_node->h_cost;
    open_set[open_set_size++] = start_node;

    while (open_set_size > 0) {
        Node* current = open_set[0];
        int current_index = 0;

        for (int i = 1; i < open_set_size; i++) {
            if (open_set[i]->f_cost < current->f_cost) {
                current = open_set[i];
                current_index = i;
            }
        }

        if (current->point.x == end.x && current->point.y == end.y) {
            printf("Path found!\n");
            Node* path_node = current;
            while (path_node != NULL) {
                printf("(%d, %d) ", path_node->point.x, path_node->point.y);
                path_node = path_node->parent;
            }
            printf("\n");
            return;
        }

        open_set[current_index] = open_set[--open_set_size];
        current->open = false;
        current->closed = true;

        Point neighbors[] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            Point neighbor = {current->point.x + neighbors[i].x, current->point.y + neighbors[i].y};

            if (is_valid(neighbor)) {
                Node* neighbor_node = &grid[neighbor.y][neighbor.x];
                if (neighbor_node->closed) continue;

                int tentative_g_cost = current->g_cost + 1;

                if (!neighbor_node->open || tentative_g_cost < neighbor_node->g_cost) {
                    neighbor_node->parent = current;
                    neighbor_node->g_cost = tentative_g_cost;
                    neighbor_node->h_cost = heuristic(neighbor, end);
                    neighbor_node->f_cost = neighbor_node->g_cost + neighbor_node->h_cost;

                    if (!neighbor_node->open) {
                        neighbor_node->open = true;
                        open_set[open_set_size++] = neighbor_node;
                    }
                }
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    initialize_grid();

    // Set start and end points
    start = (Point){0, 0};
    end = (Point){9, 9};

    // Setting some obstacles
    grid[1][2].is_obstacle = true;
    grid[2][3].is_obstacle = true;
    grid[3][4].is_obstacle = true;
    grid[4][5].is_obstacle = true;
    grid[5][2].is_obstacle = true;

    print_grid();
    a_star();

    return 0;
}