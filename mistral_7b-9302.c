//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_POINTS 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    double cx, cy, r;
} Circle;

Circle mbc(Point points[], int num_points) {
    Circle best_circle = {0};
    Point centroid = {0};
    double dx, dy, sum_x, sum_y, sum_x_squared, sum_y_squared, numerator, denominator;

    // Step 1: Compute the centroid of the point set
    for (int i = 0; i < num_points; i++) {
        sum_x += points[i].x;
        sum_y += points[i].y;
    }

    centroid.x = sum_x / num_points;
    centroid.y = sum_y / num_points;

    // Step 2: For each point, compute the distance to the centroid and the squared distance
    for (int i = 0; i < num_points; i++) {
        dx = points[i].x - centroid.x;
        dy = points[i].y - centroid.y;

        sum_x_squared += pow(points[i].x, 2);
        sum_y_squared += pow(points[i].y, 2);

        numerator += pow(dx, 2) + pow(dy, 2) - 2 * (dx * dx + dy * dy);
    }

    // Step 3: Compute the radius and center of the minimum bounding circle
    best_circle.r = sqrt(numerator / (2 * num_points));
    best_circle.cx = centroid.x + best_circle.r * dx / (2 * num_points);
    best_circle.cy = centroid.y + best_circle.r * dy / (2 * num_points);

    return best_circle;
}

int main() {
    int num_points;
    Point points[MAX_POINTS];

    scanf("%d", &num_points);

    for (int i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    Circle circle = mbc(points, num_points);

    printf("Center: (%lf, %lf)\n", circle.cx, circle.cy);
    printf("Radius: %lf\n", circle.r);

    return 0;
}