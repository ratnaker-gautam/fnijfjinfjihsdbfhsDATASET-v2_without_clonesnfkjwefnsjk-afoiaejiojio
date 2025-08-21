//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

typedef struct point {
    int x;
    int y;
} point;

point midpoint(point a, point b) {
    point mid;
    mid.x = (a.x + b.x) / 2;
    mid.y = (a.y + b.y) / 2;
    return mid;
}

point circumcircle(point center, int radius, int angle) {
    point p;
    p.x = center.x + radius * cos(angle) * 2;
    p.y = center.y + radius * sin(angle) * 2;
    return p;
}

int main() {
    point center;
    center.x = 0;
    center.y = 0;

    int radius = 50;

    point p1;
    p1.x = 100;
    p1.y = 0;

    point p2;
    p2.x = 200;
    p2.y = 100;

    point midpoint_point = midpoint(p1, p2);
    point circumcircle_point = circumcircle(center, radius, 45);

    printf("Midpoint:");
    printf("\n(x, y) = (%d, %d)", midpoint_point.x, midpoint_point.y);
    printf("\nCircumcircle point:");
    printf("\n(x, y) = (%d, %d)", circumcircle_point.x, circumcircle_point.y);

    return 0;
}