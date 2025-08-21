//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Polygon;

void read_points(Polygon *polygon) {
    printf("Enter the number of points (up to %d):\n", MAX_POINTS);
    scanf("%d", &polygon->num_points);

    polygon->points = (Point *) malloc(polygon->num_points * sizeof(Point));

    for (int i = 0; i < polygon->num_points; i++) {
        printf("Enter point %d (x,y):\n", i + 1);
        scanf("%d %d", &polygon->points[i].x, &polygon->points[i].y);
    }
}

void print_polygon(Polygon *polygon) {
    printf("Polygon with %d points:\n", polygon->num_points);
    for (int i = 0; i < polygon->num_points; i++) {
        printf("(%d, %d)\n", polygon->points[i].x, polygon->points[i].y);
    }
}

void calculate_area(Polygon *polygon) {
    int area = 0;
    for (int i = 0; i < polygon->num_points; i++) {
        int j = (i + 1) % polygon->num_points;
        area += polygon->points[i].x * polygon->points[j].y - polygon->points[j].x * polygon->points[i].y;
    }
    area /= 2;
    printf("Area of the polygon: %d\n", area);
}

void calculate_perimeter(Polygon *polygon) {
    int perimeter = 0;
    for (int i = 0; i < polygon->num_points; i++) {
        int j = (i + 1) % polygon->num_points;
        perimeter += sqrt(pow(polygon->points[i].x - polygon->points[j].x, 2) + pow(polygon->points[i].y - polygon->points[j].y, 2));
    }
    perimeter = perimeter / 1000; // converting to km
    printf("Perimeter of the polygon: %.2f km\n", perimeter);
}

int main() {
    Polygon polygon;
    read_points(&polygon);
    print_polygon(&polygon);
    calculate_area(&polygon);
    calculate_perimeter(&polygon);

    return 0;
}