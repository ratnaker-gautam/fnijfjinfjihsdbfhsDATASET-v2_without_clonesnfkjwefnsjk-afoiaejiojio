//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_POINTS 100
#define INF 1e9

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int size;
} PointSet;

// Function prototypes
double cross_product(Point a, Point b, Point c);
int compare(const void* a, const void* b);
void calculate_convex_hull(PointSet* input, PointSet* output);
void print_point_set(PointSet* pointSet);
void neon_lights();

int main() {
    neon_lights();

    PointSet input_set;
    input_set.size = 0;

    // Simulated data points in a chaotic neon city
    for (int i = 0; i < MAX_POINTS; i++) {
        input_set.points[i].x = rand() % 100 + ((double)(rand() % 100) / 100);
        input_set.points[i].y = rand() % 100 + ((double)(rand() % 100) / 100);
        input_set.size++;
    }

    printf("Cybernetic Data Points (nodes in neon city):\n");
    print_point_set(&input_set);

    PointSet convex_hull_set;
    convex_hull_set.size = 0;

    calculate_convex_hull(&input_set, &convex_hull_set);

    printf("\nConvex Hull (critical nodes):\n");
    print_point_set(&convex_hull_set);

    return 0;
}

double cross_product(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

int compare(const void* a, const void* b) {
    Point* p1 = (Point*)a;
    Point* p2 = (Point*)b;
    if (p1->x != p2->x)
        return (p1->x > p2->x) ? 1 : -1;
    return (p1->y > p2->y) ? 1 : -1;
}

void calculate_convex_hull(PointSet* input, PointSet* output) {
    // Sort the points
    qsort(input->points, input->size, sizeof(Point), compare);
    int n = input->size;

    // Build the lower hull
    for (int i = 0; i < n; i++) {
        while (output->size >= 2 && cross_product(output->points[output->size - 2], output->points[output->size - 1], input->points[i]) <= 0) {
            output->size--;
        }
        output->points[output->size++] = input->points[i];
    }

    // Build the upper hull
    int lower_size = output->size + 1;
    for (int i = n - 1; i >= 0; i--) {
        while (output->size >= lower_size && cross_product(output->points[output->size - 2], output->points[output->size - 1], input->points[i]) <= 0) {
            output->size--;
        }
        output->points[output->size++] = input->points[i];
    }

    // Remove the last point as it's repeated
    output->size--;
}

void print_point_set(PointSet* pointSet) {
    for (int i = 0; i < pointSet->size; i++) {
        printf("Node[%d]: (%.2f, %.2f)\n", i, pointSet->points[i].x, pointSet->points[i].y);
    }
    if (pointSet->size == 0) {
        printf("No nodes available.\n");
    }
}

void neon_lights() {
    printf("\n=========================\n");
    printf("  WELCOME TO THE NEON  \n");
    printf("   CYBERPUNK DATABASE    \n");
    printf("=========================\n");
    printf(" Illuminating the dark corners of the city's infrastructure...\n\n");
}