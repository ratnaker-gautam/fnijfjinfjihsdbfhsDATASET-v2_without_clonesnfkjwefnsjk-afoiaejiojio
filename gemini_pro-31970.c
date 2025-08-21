//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 10
#define PROBABILITY 0.5

typedef struct {
    int x;
    int y;
} Point;

int matrix[MATRIX_SIZE][MATRIX_SIZE];
int visited[MATRIX_SIZE][MATRIX_SIZE];

void print_matrix() {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

Point get_random_point() {
    Point point;
    point.x = rand() % MATRIX_SIZE;
    point.y = rand() % MATRIX_SIZE;
    return point;
}

int is_valid_point(Point point) {
    return point.x >= 0 && point.x < MATRIX_SIZE && point.y >= 0 && point.y < MATRIX_SIZE;
}

int is_visited(Point point) {
    return visited[point.x][point.y];
}

void visit_point(Point point) {
    visited[point.x][point.y] = 1;
}

int has_percolated() {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        if (visited[i][0] && visited[i][MATRIX_SIZE - 1]) {
            return 1;
        }
    }
    return 0;
}

void simulate_percolation() {
    srand(time(NULL));

    // Initialize the matrix and visited array
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = rand() < PROBABILITY * RAND_MAX;
            visited[i][j] = 0;
        }
    }

    // Perform the percolation simulation
    while (!has_percolated()) {
        Point point = get_random_point();
        if (is_valid_point(point) && !is_visited(point) && matrix[point.x][point.y]) {
            visit_point(point);
        }
    }
}

int main() {
    simulate_percolation();
    print_matrix();
    return 0;
}