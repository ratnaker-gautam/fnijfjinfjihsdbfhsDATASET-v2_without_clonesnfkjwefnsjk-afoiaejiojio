//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: safe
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
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx*dx + dy*dy);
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
    Point p3 = {6, 0};
    Point p4 = {9, 4};
    Point p5 = {12, 0};
    Point p6 = {15, 4};
    Point p7 = {18, 0};
    Point p8 = {21, 4};
    Point p9 = {24, 0};
    
    Line l1 = {p1, p2};
    Line l2 = {p3, p4};
    Line l3 = {p5, p6};
    Line l4 = {p7, p8};
    Line l5 = {p9, p1};
    
    Triangle t1 = {p1, p2, p3};
    Triangle t2 = {p3, p4, p5};
    Triangle t3 = {p5, p6, p7};
    Triangle t4 = {p7, p8, p9};
    Triangle t5 = {p9, p1, p2};
    
    double total_area = 0;
    
    for (int i = 0; i < 5; i++) {
        total_area += area(t1);
        total_area += area(t2);
        total_area += area(t3);
        total_area += area(t4);
        total_area += area(t5);
    }
    
    printf("Total area: %.2f\n", total_area);
    
    return 0;
}