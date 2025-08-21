//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define GRID_SIZE 10
#define THREAD_COUNT 4
#define INF 10000

typedef struct {
    int x, y; // Coordinates
} Point;

typedef struct {
    Point start;
    Point goal;
    int grid[GRID_SIZE][GRID_SIZE];
    int thread_id;
} ThreadData;

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool is_valid(int grid[GRID_SIZE][GRID_SIZE], Point p) {
    return (p.x >= 0 && p.x < GRID_SIZE && p.y >= 0 && p.y < GRID_SIZE && grid[p.x][p.y] == 0);
}

void* a_star(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    Point start = data->start;
    Point goal = data->goal;
    int grid[GRID_SIZE][GRID_SIZE];
    memcpy(grid, data->grid, sizeof(grid));

    int open_set[GRID_SIZE*GRID_SIZE][2]; // (x,y) array
    int open_set_count = 0;
    bool closed_set[GRID_SIZE][GRID_SIZE] = {false};
    
    open_set[open_set_count][0] = start.x;
    open_set[open_set_count][1] = start.y;
    open_set_count++;

    // Paths
    int came_from[GRID_SIZE][GRID_SIZE][2] = {{{-1, -1}}};
    int g_score[GRID_SIZE][GRID_SIZE];
    int f_score[GRID_SIZE][GRID_SIZE];
    
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            g_score[i][j] = INF;
            f_score[i][j] = INF;
        }
    }
    g_score[start.x][start.y] = 0;
    f_score[start.x][start.y] = heuristic(start, goal);

    while (open_set_count > 0) {
        // Find the node in open_set with the lowest f_score
        int current_index = 0;
        for (int i = 1; i < open_set_count; i++) {
            int x = open_set[i][0];
            int y = open_set[i][1];
            if (f_score[x][y] < f_score[open_set[current_index][0]][open_set[current_index][1]]) {
                current_index = i;
            }
        }

        Point current = { open_set[current_index][0], open_set[current_index][1] };

        // Check if we reached the goal
        if (current.x == goal.x && current.y == goal.y) {
            printf("Thread %d: Found path to (%d, %d)\n", data->thread_id, goal.x, goal.y);
            Point p = goal;
            while (p.x != start.x || p.y != start.y) {
                printf("(%d, %d) <- ", p.x, p.y);
                p = (Point) {came_from[p.x][p.y][0], came_from[p.x][p.y][1]};
            }
            printf("(%d, %d)\n", start.x, start.y);
            pthread_exit(NULL);
        }

        // Move current to closed set
        closed_set[current.x][current.y] = true;
        open_set[current_index][0] = open_set[--open_set_count][0];
        open_set[current_index][1] = open_set[open_set_count][1];

        // Check neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) + abs(dy) != 1) continue; // Only orthogonal moves
                Point neighbor = { current.x + dx, current.y + dy };
                if (!is_valid(grid, neighbor) || closed_set[neighbor.x][neighbor.y]) continue;

                int tentative_g_score = g_score[current.x][current.y] + 1;
                if (tentative_g_score < g_score[neighbor.x][neighbor.y]) {
                    came_from[neighbor.x][neighbor.y][0] = current.x;
                    came_from[neighbor.x][neighbor.y][1] = current.y;
                    g_score[neighbor.x][neighbor.y] = tentative_g_score;
                    f_score[neighbor.x][neighbor.y] = tentative_g_score + heuristic(neighbor, goal);

                    // If neighbor is not in open_set, add it
                    bool in_open_set = false;
                    for (int i = 0; i < open_set_count; i++) {
                        if (open_set[i][0] == neighbor.x && open_set[i][1] == neighbor.y) {
                            in_open_set = true;
                            break;
                        }
                    }
                    if (!in_open_set) {
                        open_set[open_set_count][0] = neighbor.x;
                        open_set[open_set_count][1] = neighbor.y;
                        open_set_count++;
                    }
                }
            }
        }
    }

    printf("Thread %d: No path found to (%d, %d)\n", data->thread_id, goal.x, goal.y);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[THREAD_COUNT];
    ThreadData thread_data[THREAD_COUNT];

    // Sample grid setup: 0 for free space and 1 for obstacles
    int grid[GRID_SIZE][GRID_SIZE] = {
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 0, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 1, 0}
    };

    Point start = {0, 0};
    Point goal = {9, 9};

    // Create threads to calculate paths
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_data[i].start = start;
        thread_data[i].goal = goal;
        memcpy(thread_data[i].grid, grid, sizeof(grid));
        thread_data[i].thread_id = i;

        pthread_create(&threads[i], NULL, a_star, (void*)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}