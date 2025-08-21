//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *points;
    int n;
} Polygon;

void read_points(Polygon *polygon, int n) {
    printf("Enter the coordinates of %d points:\n", n);
    for (int i = 0; i < n; i++) {
        Point point;
        scanf("%d %d", &point.x, &point.y);
        polygon->points[i] = point;
    }
}

void print_points(Polygon *polygon, int n) {
    printf("The points are:\n");
    for (int i = 0; i < n; i++) {
        printf("(%d, %d)\n", polygon->points[i].x, polygon->points[i].y);
    }
}

void calculate_area(Polygon *polygon, int n) {
    int area = 0;
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        area += polygon->points[i].x * polygon->points[j].y - polygon->points[j].x * polygon->points[i].y;
    }
    area = abs(area) / 2;
    printf("The area of the polygon is %d.\n", area);
}

void calculate_perimeter(Polygon *polygon, int n) {
    int perimeter = 0;
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        perimeter += sqrt(pow(polygon->points[i].x - polygon->points[j].x, 2) + pow(polygon->points[i].y - polygon->points[j].y, 2));
    }
    perimeter = round(perimeter);
    printf("The perimeter of the polygon is %d.\n", perimeter);
}

void calculate_centroid(Polygon *polygon, int n) {
    int x = 0, y = 0;
    for (int i = 0; i < n; i++) {
        x += polygon->points[i].x;
        y += polygon->points[i].y;
    }
    x = round(x / n);
    y = round(y / n);
    printf("The centroid of the polygon is (%d, %d).\n", x, y);
}

int main() {
    int n;
    printf("Enter the number of points:\n");
    scanf("%d", &n);

    Polygon polygon;
    polygon.points = (Point *)malloc(n * sizeof(Point));
    polygon.n = n;

    read_points(&polygon, n);
    print_points(&polygon, n);
    calculate_area(&polygon, n);
    calculate_perimeter(&polygon, n);
    calculate_centroid(&polygon, n);

    free(polygon.points);
    return 0;
}