//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;
typedef struct {
    Point p1;
    Point p2;
} Line;
typedef struct {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

double distance(Point p1, Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}
Point midpoint(Line l) {
    Point m;
    m.x = (l.p1.x + l.p2.x) / 2;
    m.y = (l.p1.y + l.p2.y) / 2;
    return m;
}
Line perpendicular_bisector(Line l) {
    Point m = midpoint(l);
    Line pb;
    pb.p1.x = m.x - (l.p2.y - l.p1.y);
    pb.p1.y = m.y + (l.p2.x - l.p1.x);
    pb.p2.x = m.x + (l.p2.y - l.p1.y);
    pb.p2.y = m.y - (l.p2.x - l.p1.x);
    return pb;
}
double area(Triangle t) {
    double a = distance(t.p1, t.p2);
    double b = distance(t.p2, t.p3);
    double c = distance(t.p3, t.p1);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}
int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Line l = {p1, p2};
    Line pb = perpendicular_bisector(l);
    printf("The perpendicular bisector of line l is: (%f, %f) -> (%f, %f)\n", pb.p1.x, pb.p1.y, pb.p2.x, pb.p2.y);
    Point p3 = {5, 2};
    Triangle t = {p1, p2, p3};
    printf("The area of triangle t is: %f\n", area(t));
    return 0;
}