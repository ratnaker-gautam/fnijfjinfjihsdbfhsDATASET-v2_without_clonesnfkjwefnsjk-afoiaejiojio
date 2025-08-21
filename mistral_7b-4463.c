//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: peaceful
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
    result.x = (dx > 0) ? (p1.x + dx / 2) : (p1.x + dx / 2 - 1);
    result.y = (dy > 0) ? (p1.y + dy / 2) : (p1.y + dy / 2 - 1);

    return result;
}

void drawLine(Point p1, Point p2, int width) {
    int dx = abs(p2.x - p1.x);
    int sx = (p2.x > p1.x) ? 1 : -1;

    int dy = abs(p2.y - p1.y);
    int sy = (p2.y > p1.y) ? 1 : -1;

    int err = dx > dy ? dx : -dy;
    int e2;

    for (int i = 0; i <= dx + dy; i++) {
        Point currentPoint = (Point) {p1.x + i * sx / (dx > 0 ? 1 : -1), p1.y + i * sy / (dy > 0 ? 1 : -1)};

        for (int j = 0; j < width; j++) {
            printf("*");
            currentPoint = midPoint(currentPoint, p1);
        }
        printf("\n");

        if (i < dx && dy > 0) {
            e2 = 2 * err;
            if (err > -dy) {
                err -= dy;
                currentPoint.x += sx;
            }
            if (err < dx) {
                err += dx;
                currentPoint.y += sy;
            }
        }
    }
}

int main() {
    Point p1 = (Point){0, 0};
    Point p2 = (Point){200, 200};

    drawLine(p1, p2, 10);

    return 0;
}