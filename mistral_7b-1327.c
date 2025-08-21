//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: synchronous
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    float x, y;
} Point;

float distance(Point p1, Point p2) {
    float dx = p1.x - p2.x;
    float dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

Point midpoint(Point p1, Point p2) {
    Point result;
    result.x = (p1.x + p2.x) / 2;
    result.y = (p1.y + p2.y) / 2;
    return result;
}

void drawCircle(Point center, float radius) {
    int x, y;
    float d;

    for (x = -1; x <= 1; x++) {
        for (y = -(int)sqrt(pow(radius, 2) - pow(x, 2)); y <= sqrt(pow(radius, 2) - pow(x, 2)); y++) {
            d = 2 * radius - x * x - y * y;
            if (d >= 0) {
                printf("*");
            }
        }
        printf("\n");
    }

    for (x = -1; x <= 1; x++) {
        for (y = sqrt(pow(radius, 2) - pow(x, 2)); y >= -(int)sqrt(pow(radius, 2) - pow(x, 2)); y--) {
            d = 2 * radius - x * x - y * y;
            if (d >= 0) {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    Point p1 = {5, 5};
    Point p2 = {7, 7};
    Point center;

    center = midpoint(p1, p2);
    printf("Midpoint: (%f, %f)\n", center.x, center.y);

    drawCircle(center, 2);

    return 0;
}