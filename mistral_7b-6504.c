//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point start, end;
    double slope, y_intercept;
} Line;

void print_point(Point p) {
    printf("(%.2f, %.2f)", p.x, p.y);
}

void print_line(Line l) {
    printf("Line: y = %.2fx + %.2f", l.slope, l.y_intercept);
}

Point read_point() {
    Point p;
    printf("Enter x and y coordinates: ");
    scanf("%lf %lf", &p.x, &p.y);
    return p;
}

Line read_line() {
    Line l;
    Point p1, p2;

    printf("Enter line 1 start point: ");
    p1 = read_point();

    printf("Enter line 1 end point: ");
    p2 = read_point();

    l.start = p1;
    l.end = p2;

    if (l.end.x == l.start.x) {
        printf("Error: Lines do not intersect.\n");
        exit(EXIT_FAILURE);
    }

    l.slope = (l.end.y - l.start.y) / (l.end.x - l.start.x);
    l.y_intercept = l.start.y - l.slope * l.start.x;

    return l;
}

Point find_intersection(Line l1, Line l2) {
    Point p;

    if (l1.slope == l2.slope) {
        printf("Error: Lines are parallel and do not intersect.\n");
        exit(EXIT_FAILURE);
    }

    p.x = (l2.y_intercept - l1.y_intercept) / (l1.slope - l2.slope);
    p.y = l1.slope * p.x + l1.y_intercept;

    return p;
}

int main() {
    Point p_intersection;
    Line l1, l2;

    printf("--- A Study in Lines ---\n");

    l1 = read_line();
    l2 = read_line();

    p_intersection = find_intersection(l1, l2);

    printf("Intersection point: ");
    print_point(p_intersection);
    printf(".\n");

    printf("Line 1: ");
    print_line(l1);
    printf(".\n");

    printf("Line 2: ");
    print_line(l2);
    printf(".\n");

    return EXIT_SUCCESS;
}