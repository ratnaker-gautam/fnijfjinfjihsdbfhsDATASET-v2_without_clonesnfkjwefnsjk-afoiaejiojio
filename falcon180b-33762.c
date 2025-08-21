//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

Point move(Point p, double dx, double dy) {
    Point q;
    q.x = p.x + dx;
    q.y = p.y + dy;
    return q;
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx*dx + dy*dy);
}

double bearing(Point p1, Point p2) {
    double y = p2.y - p1.y;
    double x = p2.x - p1.x;
    double theta = atan2(y, x);
    return theta;
}

int main() {
    Point start;
    Point end;
    Point current;

    // Initialize starting point
    start.x = 0;
    start.y = 0;

    // Initialize ending point
    end.x = 10;
    end.y = 10;

    // Initialize current position
    current = start;

    // Move to the ending point
    while (distance(current, end) > 0.1) {
        Point next = move(current, 1, 0);
        if (distance(next, end) < distance(current, end)) {
            current = next;
        } else {
            next = move(current, 0, 1);
            if (distance(next, end) < distance(current, end)) {
                current = next;
            }
        }
    }

    // Print the distance traveled
    printf("Distance traveled: %lf\n", distance(start, end));

    // Print the bearing from start to end
    printf("Bearing from start to end: %lf\n", bearing(start, end));

    return 0;
}