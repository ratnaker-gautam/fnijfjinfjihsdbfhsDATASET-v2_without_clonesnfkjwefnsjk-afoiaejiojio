//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

typedef struct Point {
    int x, y;
} Point;

// Comparator function for sorting points based on their x-coordinates
int compare(const void* vp1, const void* vp2) {
    Point* p1 = (Point*)vp1;
    Point* p2 = (Point*)vp2;
    
    if (p1->x != p2->x) {
        return p1->x - p2->x;
    }
    return p1->y - p2->y;
}

// Function to compute the orientation of an ordered triplet (p, q, r)
// It returns:
// 0 -> p, q and r are collinear
// 1 -> Clockwise
// 2 -> Counterclockwise
int orientation(Point p, Point q, Point r) {
    int val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0;  // collinear
    return (val > 0) ? 1 : 2; // clock or counterclock wise
}

// Function to return the square of the distance between two points
int distanceSquared(Point p1, Point p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

// Function for implementing the Convex Hull algorithm using Graham's Scan
void convexHull(Point points[], int n) {
    // Sort points lexicographically (by x then by y)
    qsort(points, n, sizeof(Point), compare);
    
    // There must be at least 3 points to form a convex hull
    if (n < 3) {
        printf("Convex hull is not possible with less than 3 points.\n");
        return;
    }
    
    // Initialize Result (To store the convex hull)
    Point hull[n];
    int hullIndex = 0;

    // Find the leftmost point
    int leftmost = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].x < points[leftmost].x) {
            leftmost = i;
        }
    }

    // Start from the leftmost point and keep moving counterclockwise
    // until we reach the leftmost point again
    int p = leftmost, q;
    do {
        // Add current point to the result hull
        hull[hullIndex++] = points[p];

        // Search for a point 'q' such that orientation(p, x, q) is
        // counterclockwise for all points 'x'. The idea is to keep
        // track of the previous point of p and evaluate the next
        q = (p + 1) % n; // Next point in the array
        
        for (int i = 0; i < n; i++) {
            // If i is more counterclockwise than current q, then update q
            if (orientation(points[p], points[i], points[q]) == 2) {
                q = i;
            }
        }

        // Now q is the most counterclockwise point from p
        p = q;

    } while (p != leftmost); // While we don't come back to the first point

    // Print the resulting convex hull
    printf("The points in the Convex Hull are:\n");
    for (int i = 0; i < hullIndex; i++) {
        printf("(%d, %d)\n", hull[i].x, hull[i].y);
    }
}

int main() {
    Point points[] = {{0, 3}, {2, 2}, {1, 1}, {2, 1}, {3, 0}, {0, 0}, {3, 3}};
    int n = sizeof(points) / sizeof(points[0]);

    convexHull(points, n);
    return 0;
}