//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_DEPTH 10
#define NUM_POINTS 1000000

typedef struct { double x, y; } point;
typedef struct { point p, children[3]; } branch;

void create_branch(branch *branch, double x, double y, double angle) {
    branch->p.x = x, branch->p.y = y;
    double x_new, y_new;
    x_new = x + 0.5 * cos(angle);
    y_new = y - 0.5 * sin(angle);
    create_branch(&branch->children[0], x_new, y_new, angle - M_PI / 3.0);
    create_branch(&branch->children[1], x_new - 0.5 * cos(angle - M_PI / 3.0),
                  y_new + 0.5 * sin(angle - M_PI / 3.0), angle + M_PI / 3.0);
    create_branch(&branch->children[2], x_new + 0.5 * cos(angle - M_PI / 3.0),
                  y_new - 0.5 * sin(angle - M_PI / 3.0), angle - M_PI / 3.0);
}

void generate_points(point *points, branch *root, int depth) {
    if (depth > MAX_DEPTH) return;

    points[NUM_POINTS - depth].x = root->p.x;
    points[NUM_POINTS - depth].y = root->p.y;

    generate_points(points, &root->children[0], depth + 1);
    generate_points(points, &root->children[1], depth + 1);
    generate_points(points, &root->children[2], depth + 1);
}

int main() {
    srand(time(NULL));
    point *points = malloc(NUM_POINTS * sizeof(point));
    branch tree;
    double x = 0.0, y = 0.0;
    create_branch(&tree, x, y, 0.0);

    clock_t start = clock();
    generate_points(points, &tree, 0);
    clock_t end = clock();

    double time_taken = (end - start) / CLOCKS_PER_SEC;

    printf("Time taken to generate %d points: %.16f seconds\n", NUM_POINTS, time_taken);

    char filename[100] = { 0 };
    sprintf(filename, "fractal_tree_%d_points.dat", NUM_POINTS);

    FILE *file = fopen(filename, "w");
    for (int i = 0; i < NUM_POINTS; ++i) {
        fprintf(file, "%lf %lf\n", points[i].x, points[i].y);
    }
    fclose(file);

    free(points);

    return 0;
}