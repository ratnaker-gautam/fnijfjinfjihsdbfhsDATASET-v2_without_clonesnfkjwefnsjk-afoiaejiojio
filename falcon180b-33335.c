//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: relaxed
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Polygon;

void read_points(Polygon *poly) {
    int i;
    for (i = 0; i < MAX; i++) {
        printf("Enter the coordinates of point %d (x y): ", i + 1);
        scanf("%lf %lf", &poly->points[i].x, &poly->points[i].y);
        if (i == 0) {
            poly->num_points = 1;
        } else if (poly->num_points < MAX) {
            poly->num_points++;
        } else {
            printf("Error: Maximum number of points reached.\n");
            exit(1);
        }
    }
}

void print_polygon(Polygon *poly) {
    int i;
    for (i = 0; i < poly->num_points; i++) {
        printf("(%lf, %lf) ", poly->points[i].x, poly->points[i].y);
    }
    printf("\n");
}

double distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Polygon *poly) {
    int i, j;
    double area = 0.0;
    for (i = 0, j = poly->num_points - 1; i < poly->num_points; j = i++) {
        area += (poly->points[i].x * poly->points[j].y) - (poly->points[j].x * poly->points[i].y);
    }
    return area / 2.0;
}

int main() {
    Polygon poly;
    read_points(&poly);
    printf("Polygon vertices:\n");
    print_polygon(&poly);
    printf("Polygon area: %.2lf\n", area(&poly));
    return 0;
}