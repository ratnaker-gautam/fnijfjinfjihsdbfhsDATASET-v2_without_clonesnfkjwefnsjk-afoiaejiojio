//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

// Returns the Euclidean distance between two points.
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Returns the slope of the line connecting two points.
double slope(Line l) {
    return (l.p2.y - l.p1.y) / (l.p2.x - l.p1.x);
}

// Returns the y-intercept of the line connecting two points.
double y_intercept(Line l) {
    return l.p1.y - slope(l) * l.p1.x;
}

// Returns the intersection point of two lines.
Point intersection(Line l1, Line l2) {
    double x = (y_intercept(l2) - y_intercept(l1)) / (slope(l1) - slope(l2));
    double y = slope(l1) * x + y_intercept(l1);
    return (Point) {x, y};
}

// Returns the area of the triangle formed by three points.
double triangle_area(Point p1, Point p2, Point p3) {
    return 0.5 * abs((p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y)));
}

// Returns the circumference of a circle.
double circle_circumference(Circle c) {
    return 2 * PI * c.radius;
}

// Returns the area of a circle.
double circle_area(Circle c) {
    return PI * c.radius * c.radius;
}

// Prints the results of the geometric algorithms.
void print_results(Point p1, Point p2, Line l1, Line l2, Circle c) {
    printf("Distance between points: %.2f\n", distance(p1, p2));
    printf("Slope of the line: %.2f\n", slope(l1));
    printf("Y-intercept of the line: %.2f\n", y_intercept(l1));
    printf("Intersection point of lines: (%.2f, %.2f)\n", intersection(l1, l2).x, intersection(l1, l2).y);
    printf("Area of the triangle: %.2f\n", triangle_area(p1, p2, intersection(l1, l2)));
    printf("Circumference of the circle: %.2f\n", circle_circumference(c));
    printf("Area of the circle: %.2f\n", circle_area(c));
}

int main() {
    // Define the input points, lines, and circles.
    Point p1 = {0, 0}, p2 = {1, 1};
    Line l1 = {{0, 0}, {1, 1}}, l2 = {{0, 1}, {1, 0}};
    Circle c = {{0.5, 0.5}, 1};

    // Print the results of the geometric algorithms.
    print_results(p1, p2, l1, l2, c);

    return 0;
}