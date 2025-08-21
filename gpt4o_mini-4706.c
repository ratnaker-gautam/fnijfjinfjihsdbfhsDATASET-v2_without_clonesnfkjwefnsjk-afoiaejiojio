//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x, y;
} Point;

// Function to find the orientation of the triplet (p, q, r)
// 0 --> p, q and r are collinear
// 1 --> Clockwise
// 2 --> Counterclockwise
int orientation(Point p, Point q, Point r) {
    int val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) 
        return 0; // collinear
    return (val > 0) ? 1 : 2; // clock or counterclock wise
}

// A function to compare two points according to the x coordinates
// If two points have the same x value, then we compare their y values
int compare(const void *a, const void *b) {
    Point *p1 = (Point *)a;
    Point *p2 = (Point *)b;
    if (p1->x != p2->x)
        return p1->x - p2->x;
    return p1->y - p2->y;
}

// Function to return the Convex Hull of a set of n points
// in clockwise order
void convexHull(Point points[], int n) {
    // Find the bottom-most point
    int ymin = points[0].y, min = 0;
    for (int i = 1; i < n; i++) {
        int y = points[i].y;
        if ((y < ymin) || (ymin == y && points[i].x < points[min].x)) {
            ymin = y;
            min = i;
        }
    }

    // Place the bottom-most point at the first position
    Point temp = points[0];
    points[0] = points[min];
    points[min] = temp;

    // Sort the points based on the polar angle with the first point
    qsort(&points[1], n - 1, sizeof(Point), compare);

    // Initialize the convex hull
    Point hull[n + 1];
    int m = 0; // Current number of points in the convex hull

    // Add the first three points to the hull
    hull[m++] = points[0];
    hull[m++] = points[1];
    hull[m++] = points[2];

    // Process the remaining points
    for (int i = 3; i < n; i++) {
        // Keep removing the last point from the hull while the angle formed
        // by points (m-2, m-1, i) makes a clockwise turn
        while (m > 1 && orientation(hull[m - 2], hull[m - 1], points[i]) != 2)
            m--;
        hull[m++] = points[i];
    }

    // Print the Convex Hull
    printf("Convex Hull:\n");
    for (int i = 0; i < m; i++)
        printf("(%d, %d)\n", hull[i].x, hull[i].y);
}

int main() {
    // Example of points
    Point points[] = {
        {0, 3}, {1, 1}, {2, 2}, {4, 4}, {0, 0}, 
        {1, 2}, {3, 1}, {3, 3}
    };
    int n = sizeof(points) / sizeof(points[0]);

    convexHull(points, n);
    return 0;
}