//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_POINTS 100
#define COLOR_RESET "\033[0m"
#define COLOR_GREEN "\033[32m"
#define COLOR_BLUE "\033[34m"

typedef struct {
    int x, y;
} Point;

// Function to find the orientation of the triplet (p, q, r)
// Returns:
// 0 -> p, q and r are collinear
// 1 -> Clockwise
// 2 -> Counterclockwise
int orientation(Point p, Point q, Point r) {
    int val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0; // Collinear
    return (val > 0) ? 1 : 2; // Clockwise or Counterclockwise
}

// Function to generate random points
void generateRandomPoints(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
}

// Function to print points
void printPoints(Point points[], int n) {
    printf(COLOR_GREEN "Points:\n" COLOR_RESET);
    for (int i = 0; i < n; i++) {
        printf("(%d, %d) ", points[i].x, points[i].y);
    }
    printf("\n");
}

// Function to find the convex hull using the Gift Wrapping algorithm
void convexHull(Point points[], int n) {
    if (n < 3) {
        printf(COLOR_BLUE "Convex hull not possible with less than 3 points.\n" COLOR_RESET);
        return;
    }
    
    int l = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].x < points[l].x) {
            l = i;
        }
    }

    int p = l, q;
    printf(COLOR_GREEN "Convex Hull points:\n" COLOR_RESET);
    do {
        // Print current point
        printf("(%d, %d) ", points[p].x, points[p].y);
        
        // Search for the next point in the convex hull
        q = (p + 1) % n;
        for (int i = 0; i < n; i++) {
            if (orientation(points[p], points[i], points[q]) == 2) {
                q = i;
            }
        }
        p = q; // Move to the next point
    } while (p != l);
    
    printf("\n");
}

int main() {
    srand(time(NULL));
    
    int n = rand() % (MAX_POINTS - 2) + 3; // At least 3 points
    Point points[MAX_POINTS];
    
    generateRandomPoints(points, n);
    printPoints(points, n);
    convexHull(points, n);
    
    return 0;
}