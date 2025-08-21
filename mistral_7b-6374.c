//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

double euclidean_distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double manhattan_distance(Point p1, Point p2) {
    return fabs(p2.x - p1.x) + fabs(p2.y - p1.y);
}

double chebyshev_distance(Point p1, Point p2) {
    double max_diff = fmax(fabs(p2.x - p1.x), fabs(p2.y - p1.y));
    return max_diff;
}

int are_collinear(Point p1, Point p2, Point p3) {
    double area = (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
    return (area == 0) ? 1 : 0;
}

int main() {
    int n;
    Point *points;

    scanf("%d", &n);

    points = (Point *)calloc(n, sizeof(Point));

    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    Point p1, p2, p3;
    double dist_euclidean, dist_manhattan, dist_chebyshev;

    scanf("(%lf %lf) (%lf %lf) (%lf %lf)", &p1.x, &p1.y, &p2.x, &p2.y, &p3.x, &p3.y);

    dist_euclidean = euclidean_distance(p1, p2);
    dist_manhattan = manhattan_distance(p1, p2);
    dist_chebyshev = chebyshev_distance(p1, p2);

    printf("Euclidean distance between %(.2f,%.2f) and %(.2f,%.2f) is %.2f\n", p1.x, p1.y, p2.x, p2.y, dist_euclidean);
    printf("Manhattan distance between %(.2f,%.2f) and %(.2f,%.2f) is %.2f\n", p1.x, p1.y, p2.x, p2.y, dist_manhattan);
    printf("Chebyshev distance between %(.2f,%.2f) and %(.2f,%.2f) is %.2f\n", p1.x, p1.y, p2.x, p2.y, dist_chebyshev);

    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; j < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                if (are_collinear(points[i], points[j], points[k])) {
                    printf("Points %d, %d, and %d are collinear.\n", i + 1, j + 1, k + 1);
                }
            }
        }
    }

    free(points);

    return 0;
}