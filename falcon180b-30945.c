//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 1000
#define PI 3.14159265358979323846

struct Point {
    double x;
    double y;
};

struct Rectangle {
    struct Point topLeft;
    struct Point bottomRight;
};

struct Circle {
    struct Point center;
    double radius;
};

void generateRandomPoints(struct Point points[], int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        points[i].x = rand() % SIZE;
        points[i].y = rand() % SIZE;
    }
}

void calculateRectangleArea(struct Rectangle rect) {
    double area = 0;
    for (int i = rect.topLeft.x; i <= rect.bottomRight.x; i++) {
        for (int j = rect.topLeft.y; j <= rect.bottomRight.y; j++) {
            area += 1;
        }
    }
    printf("Rectangle area: %f\n", area);
}

void calculateCircleArea(struct Circle circle) {
    double area = PI * pow(circle.radius, 2);
    printf("Circle area: %f\n", area);
}

int main() {
    srand(time(NULL));
    struct Point points[100];
    generateRandomPoints(points, 100);

    struct Rectangle rect;
    rect.topLeft.x = 0;
    rect.topLeft.y = 0;
    rect.bottomRight.x = SIZE - 1;
    rect.bottomRight.y = SIZE - 1;

    struct Circle circle;
    circle.center.x = SIZE / 2;
    circle.center.y = SIZE / 2;
    circle.radius = SIZE / 2;

    calculateRectangleArea(rect);
    calculateCircleArea(circle);

    return 0;
}