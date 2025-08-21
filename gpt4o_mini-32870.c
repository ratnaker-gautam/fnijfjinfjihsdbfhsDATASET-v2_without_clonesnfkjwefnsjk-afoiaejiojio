//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

typedef struct Point {
    int x, y;
} Point;

int orientation(Point p, Point q, Point r) {
    int val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0;  // collinear
    return (val > 0) ? 1 : 2; // clock or counterclockwise
}

int compare(const void* vp1, const void* vp2) {
    Point* p1 = (Point*)vp1;
    Point* p2 = (Point*)vp2;
    return (p1->y - p2->y) ? (p1->y - p2->y) : (p1->x - p2->x);
}

void convexHull(Point points[], int n) {
    if (n < 3) {
        printf("Convex hull is not possible with less than 3 points.\n");
        return;
    }

    // Find the point with the lowest y-coordinate
    // If there are multiple points with the same y, choose the one with the lowest x-coordinate
    qsort(points, n, sizeof(Point), compare);
    Point p0 = points[0];

    Point hull[n]; // Array to store the convex hull points
    int hull_index = 0;

    // Start from the leftmost point and keep moving counterclockwise
    int current = 0;
    do {
        hull[hull_index++] = points[current];
        int next = (current + 1) % n;

        for (int i = 0; i < n; i++) {
            if (orientation(hull[hull_index - 1], points[i], points[next]) == 2) {
                next = i;
            }
        }
        current = next;
    } while (current != 0); // While we don't wrap around to the first point

    // Print the convex hull points
    printf("Convex Hull:\n");
    for (int i = 0; i < hull_index; i++) {
        printf("(%d, %d)\n", hull[i].x, hull[i].y);
    }
}

int main() {
    Point points[] = {{0, 3}, {1, 1}, {2, 2}, {4, 4}, {0, 0}, {1, 2}, {3, 1}, {3, 3}};
    int n = sizeof(points) / sizeof(points[0]);

    convexHull(points, n);
    return 0;
}