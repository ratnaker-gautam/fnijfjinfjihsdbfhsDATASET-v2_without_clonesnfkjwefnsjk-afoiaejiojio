//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: futuristic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846
#define EPSILON 0.000001

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Polygon;

void read_polygon(Polygon *polygon) {
    int i;
    for (i = 0; i < polygon->num_points; i++) {
        printf("Enter point %d: ", i);
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

void print_polygon(Polygon *polygon) {
    int i;
    for (i = 0; i < polygon->num_points; i++) {
        printf("(%lf, %lf) ", polygon->points[i].x, polygon->points[i].y);
    }
    printf("\n");
}

void polygon_area(Polygon *polygon, double *area) {
    int i, j;
    double sum = 0.0;

    for (i = 0, j = polygon->num_points - 1; i < polygon->num_points; j = i++) {
        sum += polygon->points[i].x * polygon->points[j].y - polygon->points[j].x * polygon->points[i].y;
    }

    *area = abs(sum) / 2.0;
}

void polygon_perimeter(Polygon *polygon, double *perimeter) {
    int i;
    double sum = 0.0;

    for (i = 0; i < polygon->num_points; i++) {
        sum += sqrt(pow(polygon->points[i].x - polygon->points[(i + 1) % polygon->num_points].x, 2.0) + pow(polygon->points[i].y - polygon->points[(i + 1) % polygon->num_points].y, 2.0));
    }

    *perimeter = sum;
}

int main() {
    Polygon polygon;
    int num_points;

    printf("Enter the number of points in the polygon: ");
    scanf("%d", &num_points);

    polygon.points = (Point *)malloc(num_points * sizeof(Point));
    polygon.num_points = num_points;

    printf("Enter the polygon points:\n");
    read_polygon(&polygon);

    double area, perimeter;
    polygon_area(&polygon, &area);
    polygon_perimeter(&polygon, &perimeter);

    printf("Polygon area: %lf\n", area);
    printf("Polygon perimeter: %lf\n", perimeter);

    return 0;
}