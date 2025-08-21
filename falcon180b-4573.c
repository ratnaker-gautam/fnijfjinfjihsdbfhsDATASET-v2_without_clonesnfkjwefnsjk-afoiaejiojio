//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Polygon;

void read_points(Polygon *poly) {
    printf("Enter the number of points in the polygon: ");
    scanf("%d", &poly->num_points);

    poly->points = (Point *)malloc(poly->num_points * sizeof(Point));

    for (int i = 0; i < poly->num_points; i++) {
        printf("Enter the coordinates of point %d: ", i + 1);
        scanf("%lf %lf", &poly->points[i].x, &poly->points[i].y);
    }
}

void print_polygon(Polygon *poly) {
    printf("Polygon with %d points:\n", poly->num_points);

    for (int i = 0; i < poly->num_points; i++) {
        printf("(%lf, %lf)\n", poly->points[i].x, poly->points[i].y);
    }
}

void calculate_area(Polygon *poly) {
    double area = 0.0;

    for (int i = 0; i < poly->num_points - 1; i++) {
        Point *p1 = &poly->points[i];
        Point *p2 = &poly->points[i + 1];

        area += p1->x * p2->y - p2->x * p1->y;
    }

    area /= 2.0;

    printf("The area of the polygon is %lf\n", area);
}

void calculate_perimeter(Polygon *poly) {
    double perimeter = 0.0;

    for (int i = 0; i < poly->num_points - 1; i++) {
        Point *p1 = &poly->points[i];
        Point *p2 = &poly->points[i + 1];

        perimeter += sqrt(pow(p1->x - p2->x, 2.0) + pow(p1->y - p2->y, 2.0));
    }

    perimeter += sqrt(pow(poly->points[poly->num_points - 1].x - poly->points[0].x, 2.0) + pow(poly->points[poly->num_points - 1].y - poly->points[0].y, 2.0));

    printf("The perimeter of the polygon is %lf\n", perimeter);
}

int main() {
    Polygon poly;

    read_points(&poly);
    print_polygon(&poly);

    calculate_area(&poly);
    calculate_perimeter(&poly);

    return 0;
}