//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

Point midPoint(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;

    Point result;
    result.x = (dx > 0) ? (p1.x + dx / 2.0) : (p1.x + dx / 2.0 - dx);
    result.y = p1.y + dy / 2.0;

    return result;
}

void drawLine(Point p1, Point p2, int thickness) {
    double dx = abs(p2.x - p1.x);
    double dy = abs(p2.y - p1.y);
    int xIncrement = (p2.x >= p1.x) ? 1 : -1;
    int yIncrement = (p2.y >= p1.y) ? 1 : -1;
    int error = dx > dy ? dx : -dy;

    printf("(%lf, %lf) -> (%lf, %lf)\n", p1.x, p1.y, p2.x, p2.y);

    for (; ; ) {
        printf("*");
        if (p1.x == p2.x && p1.y == p2.y) {
            break;
        }

        Point currentPoint = (Point) { p1.x, p1.y };
        if (error > -dx) {
            p1.x += xIncrement;
            error -= dx;
        }
        if (error < -dy) {
            p1.y += yIncrement;
            error += dy;
        }
    }

    for (int i = 0; i < thickness; i++) {
        printf("*");
    }
}

int main() {
    Point p1 = { 1.0, 1.0 };
    Point p2 = { 3.0, 3.0 };

    Point mid = midPoint(p1, p2);

    printf("Midpoint: (%lf, %lf)\n", mid.x, mid.y);

    drawLine(p1, p2, 5);

    return 0;
}