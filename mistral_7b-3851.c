//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: complete
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

Point midpoint(Point p1, Point p2) {
    Point result;
    result.x = (p1.x + p2.x) / 2;
    result.y = (p1.y + p2.y) / 2;
    return result;
}

Point circleCenter(Point p1, Point p2, double radius) {
    Point center;
    double distanceBetweenPoints = distance(p1, p2);

    if (distanceBetweenPoints > radius) {
        printf("Error: Points are not on the same circle.\n");
        return (Point){0, 0};
    }

    center.x = midpoint(p1, p2).x;
    center.y = midpoint(p1, p2).y - radius * (distanceBetweenPoints / (2 * radius));

    return center;
}

int main() {
    Point p1 = {2, 3};
    Point p2 = {4, 5};
    double radius = 2;

    Point center = circleCenter(p1, p2, radius);

    if (center.x && center.y) {
        printf("Circle center: (%lf, %lf)\n", center.x, center.y);
    } else {
        printf("Error in calculation.\n");
    }

    return 0;
}