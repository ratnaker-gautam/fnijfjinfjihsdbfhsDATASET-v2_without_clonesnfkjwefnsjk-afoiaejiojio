//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
} Point;

// Function to compare two points based on their polar angle with respect to the anchor
int compare(const void* vp1, const void* vp2) {
    Point* p1 = (Point *)vp1;
    Point* p2 = (Point *)vp2;
    return p1->y - p2->y ? p1->y - p2->y : p1->x - p2->x;
}

// Function to find the orientation of the ordered triplet (p, q, r)
// Returns 0 if collinear, 1 if clockwise, -1 if counterclockwise
int orientation(Point p, Point q, Point r) {
    int val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    return (val > 0) ? 1 : (val < 0) ? -1 : 0;
}

// Function to compute the convex hull using the Graham scan algorithm
void convexHull(Point points[], int n) {
    // Step 1: Find the point with the lowest y-coordinate (and left-most if tie)
    Point anchor = points[0];
    for (int i = 1; i < n; i++) {
        if (points[i].y < anchor.y || (points[i].y == anchor.y && points[i].x < anchor.x)) {
            anchor = points[i];
        }
    }
    
    // Step 2: Sort points based on the angle with respect to the anchor
    qsort(points, n, sizeof(Point), compare);
    
    // Step 3: Create a stack for finding the convex hull
    Point hull[n];
    int hullSize = 0;
    
    // Add the first three points to the stack
    hull[hullSize++] = points[0];
    hull[hullSize++] = points[1];
    hull[hullSize++] = points[2];
    
    // Step 4: Process remaining points
    for (int i = 3; i < n; i++) {
        while (hullSize >= 2 && orientation(hull[hullSize - 2], hull[hullSize - 1], points[i]) != -1) {
            hullSize--;
        }
        hull[hullSize++] = points[i];
    }

    // Step 5: Print the convex hull points
    printf("Convex Hull:\n");
    for (int i = 0; i < hullSize; i++) {
        printf("(%d, %d) ", hull[i].x, hull[i].y);
    }
    printf("\n");

    // Step 6 (Optional): Visualize the convex hull
    visualize(points, n, hull, hullSize);
}

void visualize(Point points[], int n, Point hull[], int hullSize) {
    printf("Visual Representation:\n");
    for (int y = 10; y >= 0; y--) {
        for (int x = 0; x <= 10; x++) {
            int isHull = 0;
            for (int j = 0; j < hullSize; j++) {
                if (hull[j].x == x && hull[j].y == y) {
                    isHull = 1;
                    break;
                }
            }
            if (isHull) {
                printf("* ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    Point points[] = {
        {1, 1}, {2, 5}, {3, 3}, {5, 3}, {3, 2}, 
        {3, 0}, {4, 4}, {0, 2}, {2, 2}, {4, 0}
    };
    int n = sizeof(points) / sizeof(points[0]);
    
    printf("Input Points:\n");
    for (int i = 0; i < n; i++) {
        printf("(%d, %d) ", points[i].x, points[i].y);
    }
    printf("\n");
    
    convexHull(points, n);
    
    return 0;
}