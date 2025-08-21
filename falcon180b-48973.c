//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NODES (ROWS*COLS)
#define PI 3.14159

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point p;
    double dist;
} Node;

Node nodes[NODES];

void init() {
    for (int i = 0; i < NODES; i++) {
        nodes[i].p.x = rand() % ROWS;
        nodes[i].p.y = rand() % COLS;
        nodes[i].dist = 0.0;
    }
}

int is_valid(int x, int y) {
    return x >= 0 && x < ROWS && y >= 0 && y < COLS;
}

void connect(int i, int j) {
    if (is_valid(i, j)) {
        nodes[i].dist += sqrt(pow(nodes[i].p.x - nodes[j].p.x, 2) + pow(nodes[i].p.y - nodes[j].p.y, 2));
        nodes[j].dist += sqrt(pow(nodes[i].p.x - nodes[j].p.x, 2) + pow(nodes[i].p.y - nodes[j].p.y, 2));
    }
}

void percolate() {
    for (int i = 0; i < NODES; i++) {
        for (int j = i + 1; j < NODES; j++) {
            if (nodes[i].dist < nodes[j].dist) {
                double temp = nodes[i].dist;
                nodes[i].dist = nodes[j].dist;
                nodes[j].dist = temp;
            }
        }
    }
}

void print_solution() {
    for (int i = 0; i < NODES; i++) {
        printf("Node %d: (%d, %d)\n", i, nodes[i].p.x, nodes[i].p.y);
        printf("Distance: %.2f\n\n", nodes[i].dist);
    }
}

int main() {
    srand(time(NULL));
    init();
    percolate();
    print_solution();
    return 0;
}