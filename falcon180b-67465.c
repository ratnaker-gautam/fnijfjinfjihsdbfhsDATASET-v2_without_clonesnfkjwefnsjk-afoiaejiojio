//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define PI 3.14159

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Polygon;

void read_points(Polygon *polygon) {
    char input[100];
    int x, y;
    printf("Enter the number of points: ");
    scanf("%d", &polygon->num_points);
    polygon->points = (Point *)malloc(polygon->num_points * sizeof(Point));
    for (int i = 0; i < polygon->num_points; i++) {
        printf("Enter point %d (x,y): ", i+1);
        scanf("%s", input);
        sscanf(input, "%d,%d", &x, &y);
        polygon->points[i].x = x;
        polygon->points[i].y = y;
    }
}

void print_polygon(Polygon *polygon) {
    printf("Polygon with %d points:\n", polygon->num_points);
    for (int i = 0; i < polygon->num_points; i++) {
        printf("(%d,%d)\n", polygon->points[i].x, polygon->points[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double perimeter(Polygon *polygon) {
    double perimeter = 0;
    for (int i = 0; i < polygon->num_points - 1; i++) {
        perimeter += distance(polygon->points[i], polygon->points[i+1]);
    }
    return perimeter;
}

double area(Polygon *polygon) {
    double area = 0;
    for (int i = 0; i < polygon->num_points - 1; i++) {
        area += (polygon->points[i].x * polygon->points[i+1].y) - (polygon->points[i].y * polygon->points[i+1].x);
    }
    return area / 2;
}

int main() {
    Polygon polygon;
    read_points(&polygon);
    print_polygon(&polygon);
    printf("Perimeter: %.2f\n", perimeter(&polygon));
    printf("Area: %.2f\n", area(&polygon));
    return 0;
}