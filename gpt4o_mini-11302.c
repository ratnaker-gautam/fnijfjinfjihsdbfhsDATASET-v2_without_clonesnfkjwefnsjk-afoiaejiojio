//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a point
typedef struct {
    double x;
    double y;
} Point;

// Function to compare two points based on y-coordinate, and x-coordinate for ties
int compare(const void *a, const void *b) {
    Point *p1 = (Point *)a;
    Point *p2 = (Point *)b;

    if (p1->y > p2->y) return 1;
    if (p1->y < p2->y) return -1;
    return (p1->x > p2->x) ? 1 : -1;
}

// Function to calculate the orientation of the triplet (p, q, r)
// Returns:
 // 0 -> p, q and r are collinear
 // 1 -> Clockwise
 // 2 -> Counterclockwise
int orientation(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    return (val > 0) ? 1 : (val < 0) ? 2 : 0;
}

// Function to implement Graham's Scan Algorithm to find the convex hull
void convexHull(Point points[], int n) {
    // Step 1: Find the point with the lowest y-coordinate, break ties by x-coordinate
    qsort(points, n, sizeof(Point), compare);

    // The first point is the starting point
    Point anchor = points[0];
    printf("Starting point: (%.2f, %.2f)\n", anchor.x, anchor.y);

    // Step 2: Sort points based on polar angle with respect to the anchor
    qsort(points + 1, n - 1, sizeof(Point), (int (*)(const void *, const void *)) orientation);

    // Step 3: Create an empty stack and push the first three points
    Point stack[n + 1];
    int top = 0;

    stack[top++] = points[0];
    stack[top++] = points[1];
    stack[top++] = points[2];

    // Step 4: Process the remaining points
    for (int i = 3; i < n; i++) {
        while (top > 1 && orientation(stack[top - 2], stack[top - 1], points[i]) != 2) {
            top--;
        }
        stack[top++] = points[i];
    }

    // Step 5: Print the points in the convex hull
    printf("Convex Hull points:\n");
    for (int i = 0; i < top; i++) {
        printf("(%.2f, %.2f)\n", stack[i].x, stack[i].y);
    }
}

int main(int argc, char *argv[]) {
    // Example set of points
    Point points[] = {
        {0, 3}, {2, 2}, {1, 1}, {2, 1}, {3, 0}, 
        {0, 0}, {3, 3}, {2, 3}, {-1, 2}
    };
    
    int n = sizeof(points) / sizeof(points[0]);
    
    // Function call to find the convex hull
    convexHull(points, n);
    
    return 0;
}