//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define EPSILON 0.0001

typedef struct {
    double x;
    double y;
} Point;

void fractal_generation(double x1, double y1, double x2, double y2, int max_iterations) {
    Point p1 = {x1, y1};
    Point p2 = {x2, y2};
    Point current_point = {0, 0};
    int iterations = 0;

    while (iterations < max_iterations) {
        double dx = p2.x - p1.x;
        double dy = p2.y - p1.y;
        double x = p1.x + iterations * dx / max_iterations;
        double y = p1.y + iterations * dy / max_iterations;
        double distance = sqrt(dx * dx + dy * dy);
        double angle = atan2(dy, dx);

        if (distance > EPSILON) {
            current_point.x = x + cos(angle) * EPSILON;
            current_point.y = y + sin(angle) * EPSILON;
        } else {
            current_point.x = x;
            current_point.y = y;
        }

        if (iterations == 0) {
            printf("(%0.2f, %0.2f)\n", current_point.x, current_point.y);
        }

        iterations++;
    }
}

int main() {
    double x1, y1, x2, y2;
    int max_iterations;

    printf("Enter the coordinates of the first point: ");
    scanf("%lf %lf", &x1, &y1);
    printf("Enter the coordinates of the second point: ");
    scanf("%lf %lf", &x2, &y2);
    printf("Enter the maximum number of iterations: ");
    scanf("%d", &max_iterations);

    fractal_generation(x1, y1, x2, y2, max_iterations);

    return 0;
}