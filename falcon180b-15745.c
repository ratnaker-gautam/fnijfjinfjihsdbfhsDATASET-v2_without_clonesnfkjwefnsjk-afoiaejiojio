//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

Point* create_point(double x, double y) {
    Point* new_point = (Point*)malloc(sizeof(Point));
    new_point->x = x;
    new_point->y = y;
    return new_point;
}

Line* create_line(Point start, Point end) {
    Line* new_line = (Line*)malloc(sizeof(Line));
    new_line->start = start;
    new_line->end = end;
    return new_line;
}

Circle* create_circle(Point center, double radius) {
    Circle* new_circle = (Circle*)malloc(sizeof(Circle));
    new_circle->center = center;
    new_circle->radius = radius;
    return new_circle;
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double line_length(Line line) {
    return distance(line.start, line.end);
}

double circle_area(Circle circle) {
    return PI * pow(circle.radius, 2);
}

double circle_circumference(Circle circle) {
    return 2 * PI * circle.radius;
}

int main() {
    Point point1 = {1, 2};
    Point point2 = {4, 6};
    Point point3 = {7, 8};

    Line line1 = {{1, 2}, {4, 6}};
    Line line2 = {{7, 8}, {1, 2}};

    Circle circle1 = {{3, 4}, 5};

    printf("Distance between point1 and point2: %lf\n", distance(point1, point2));
    printf("Line length of line1: %lf\n", line_length(line1));
    printf("Circle area of circle1: %lf\n", circle_area(circle1));
    printf("Circle circumference of circle1: %lf\n", circle_circumference(circle1));

    return 0;
}