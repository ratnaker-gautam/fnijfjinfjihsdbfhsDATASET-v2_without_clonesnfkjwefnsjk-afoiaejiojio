//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: mathematical
#include <stdio.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

int is_collinear(Point p1, Point p2, Point p3) {
    double area = (p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y)) / 2.0;
    return (area == 0.0);
}

int is_convex(Point p1, Point p2, Point p3) {
    double cross_product = (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
    return (cross_product > 0.0);
}

int is_concave(Point p1, Point p2, Point p3) {
    return (!is_convex(p1, p2, p3));
}

int main() {
    Point p1 = {0.0, 0.0};
    Point p2 = {1.0, 1.0};
    Point p3 = {2.0, 0.0};
    Point p4 = {3.0, -1.0};
    Point p5 = {4.0, -2.0};

    if (is_collinear(p1, p2, p3)) {
        printf("p1, p2, and p3 are collinear.\n");
    } else {
        printf("p1, p2, and p3 are not collinear.\n");
    }

    if (is_convex(p1, p2, p3)) {
        printf("p1, p2, and p3 form a convex polygon.\n");
    } else {
        printf("p1, p2, and p3 do not form a convex polygon.\n");
    }

    if (is_concave(p1, p2, p3)) {
        printf("p1, p2, and p3 form a concave polygon.\n");
    } else {
        printf("p1, p2, and p3 do not form a concave polygon.\n");
    }

    if (is_collinear(p1, p4, p5)) {
        printf("p1, p4, and p5 are collinear.\n");
    } else {
        printf("p1, p4, and p5 are not collinear.\n");
    }

    if (is_convex(p1, p4, p5)) {
        printf("p1, p4, and p5 form a convex polygon.\n");
    } else {
        printf("p1, p4, and p5 do not form a convex polygon.\n");
    }

    if (is_concave(p1, p4, p5)) {
        printf("p1, p4, and p5 form a concave polygon.\n");
    } else {
        printf("p1, p4, and p5 do not form a concave polygon.\n");
    }

    return 0;
}