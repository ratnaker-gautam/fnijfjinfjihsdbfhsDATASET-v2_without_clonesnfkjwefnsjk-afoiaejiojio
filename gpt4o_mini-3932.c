//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to determine the orientation of the triplet (p, q, r)
// 0 --> p, q and r are collinear
// 1 --> Clockwise
// 2 --> Counterclockwise
int orientation(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0; // Collinear
    return (val > 0) ? 1 : 2; // Clockwise or Counterclockwise
}

// Function to find the convex hull of a set of points
void convexHull(Point points[], int n) {
    if (n < 3) {
        printf("Convex hull not possible with less than 3 points.\n");
        return;
    }
    int hull[n]; 
    int hullSize = 0;

    // Find the leftmost point
    int leftmost = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].x < points[leftmost].x) {
            leftmost = i;
        }
    }

    int p = leftmost, q;
    do {
        hull[hullSize++] = p; // Add current point to the hull
        q = (p + 1) % n; // Next point in the set
        for (int i = 0; i < n; i++) {
            // If i is more counterclockwise than current q, update q
            if (orientation(points[p], points[i], points[q]) == 2) {
                q = i;
            }
        }
        p = q; // Move to next point
    } while (p != leftmost); // While we don't return to the first point

    // Print the convex hull points
    printf("Points in the Convex Hull:\n");
    for (int i = 0; i < hullSize; i++) {
        printf("(%.2f, %.2f)\n", points[hull[i]].x, points[hull[i]].y);
    }
}

// Function to generate random points for testing
void generateRandomPoints(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        points[i].x = (double)(rand() % 100);
        points[i].y = (double)(rand() % 100);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int n = 10; // Number of points
    Point points[n];

    generateRandomPoints(points, n); // Generate random points
    printf("Generated Points:\n");
    for (int i = 0; i < n; i++) {
        printf("(%.2f, %.2f)\n", points[i].x, points[i].y);
    }

    convexHull(points, n); // Calculate and display the convex hull

    return 0;
}