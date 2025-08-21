//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#define GRID_SIZE 100
#define PERCOLATION_THRESHOLD 0.592746

typedef struct {
    int x;
    int y;
} Point;

int grid[GRID_SIZE][GRID_SIZE];
int open_sites;
int cluster_sizes[GRID_SIZE * GRID_SIZE];
int cluster_count;

Point queue[GRID_SIZE * GRID_SIZE];
int queue_front;
int queue_rear;

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void open_site(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return;
    }
    if (grid[x][y] == 1) {
        return;
    }
    grid[x][y] = 1;
    open_sites++;
}

int is_open(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return 0;
    }
    return grid[x][y] == 1;
}

void add_to_queue(int x, int y) {
    queue[queue_rear].x = x;
    queue[queue_rear].y = y;
    queue_rear++;
}

Point pop_from_queue() {
    Point p = queue[queue_front];
    queue_front++;
    return p;
}

int is_queue_empty() {
    return queue_front == queue_rear;
}

int cluster_size(int x, int y) {
    if (!is_open(x, y)) {
        return 0;
    }
    int size = 1;
    grid[x][y] = -1;
    add_to_queue(x, y);
    while (!is_queue_empty()) {
        Point p = pop_from_queue();
        if (is_open(p.x - 1, p.y)) {
            grid[p.x - 1][p.y] = -1;
            add_to_queue(p.x - 1, p.y);
            size++;
        }
        if (is_open(p.x + 1, p.y)) {
            grid[p.x + 1][p.y] = -1;
            add_to_queue(p.x + 1, p.y);
            size++;
        }
        if (is_open(p.x, p.y - 1)) {
            grid[p.x][p.y - 1] = -1;
            add_to_queue(p.x, p.y - 1);
            size++;
        }
        if (is_open(p.x, p.y + 1)) {
            grid[p.x][p.y + 1] = -1;
            add_to_queue(p.x, p.y + 1);
            size++;
        }
    }
    return size;
}

void count_clusters() {
    cluster_count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                cluster_sizes[cluster_count] = cluster_size(i, j);
                cluster_count++;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    int num_sites = (int) (GRID_SIZE * GRID_SIZE * PERCOLATION_THRESHOLD);
    for (int i = 0; i < num_sites; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        open_site(x, y);
    }
    count_clusters();
    printf("Number of open sites: %d\n", open_sites);
    printf("Number of clusters: %d\n", cluster_count);
    printf("Cluster sizes:\n");
    for (int i = 0; i < cluster_count; i++) {
        printf("%d\n", cluster_sizes[i]);
    }
    return 0;
}