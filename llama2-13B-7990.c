//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a struct to represent a point in 2D space
struct Point {
    int x;
    int y;
};

// Define a function to calculate the distance between two points
int distance(struct Point p1, struct Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Define a function to calculate the midpoint of two points
struct Point midpoint(struct Point p1, struct Point p2) {
    return (struct Point) {
        .x = (p1.x + p2.x) / 2,
        .y = (p1.y + p2.y) / 2
    };
}

// Define a function to find the closest point on a line segment to a point
struct Point closest_point(struct Point p1, struct Point p2, struct Point q) {
    int dx = p2.x - p1.x;
    int dy = p2.y - p1.y;
    int d = sqrt(dx * dx + dy * dy);
    if (d == 0) {
        return p1;
    }
    int t = (q.x - p1.x) * dx / d;
    int ty = (q.y - p1.y) * dy / d;
    return (struct Point) {
        .x = p1.x + t * dx,
        .y = p1.y + t * dy
    };
}

int main() {
    struct Point p1 = {3, 4};
    struct Point p2 = {6, 8};
    struct Point q = {1, 2};

    // Find the midpoint of the line segment
    struct Point mid = midpoint(p1, p2);
    printf("Midpoint: (%d, %d)\n", mid.x, mid.y);

    // Find the closest point on the line segment to the point q
    struct Point closest = closest_point(p1, p2, q);
    printf("Closest point: (%d, %d)\n", closest.x, closest.y);

    return 0;
}