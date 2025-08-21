//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a Point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Structure to represent a Line Segment
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function prototypes
double calculateDistance(Point a, Point b);
int checkIntersection(LineSegment l1, LineSegment l2);
void printPoint(Point p);
void printLineSegment(LineSegment l);
void generateRandomPoints(Point *points, int numPoints);

int main() {
    int numSegments = 5;
    LineSegment segments[numSegments];

    // Generate random line segments
    for (int i = 0; i < numSegments; i++) {
        segments[i].p1 = (Point){rand() % 100, rand() % 100};
        segments[i].p2 = (Point){rand() % 100, rand() % 100};
        printLineSegment(segments[i]);
    }

    printf("\nChecking for intersections among line segments:\n");

    for (int i = 0; i < numSegments; i++) {
        for (int j = i + 1; j < numSegments; j++) {
            if (checkIntersection(segments[i], segments[j])) {
                printf("Line segments %d and %d intersect.\n", i, j);
            } else {
                printf("Line segments %d and %d do not intersect.\n", i, j);
            }
        }
    }

    return 0;
}

// Function to calculate distance between two points
double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to check if two line segments intersect
int checkIntersection(LineSegment l1, LineSegment l2) {
    double a1 = l1.p2.y - l1.p1.y;
    double b1 = l1.p1.x - l1.p2.x;
    double c1 = a1 * l1.p1.x + b1 * l1.p1.y;

    double a2 = l2.p2.y - l2.p1.y;
    double b2 = l2.p1.x - l2.p2.x;
    double c2 = a2 * l2.p1.x + b2 * l2.p1.y;

    double determinant = a1 * b2 - a2 * b1;

    // Lines are parallel
    if (determinant == 0) {
        return 0;
    } else {
        double x = (b2 * c1 - b1 * c2) / determinant;
        double y = (a1 * c2 - a2 * c1) / determinant;

        // Check if the intersection point lies on both segments
        if (x >= fmin(l1.p1.x, l1.p2.x) && x <= fmax(l1.p1.x, l1.p2.x) &&
            x >= fmin(l2.p1.x, l2.p2.x) && x <= fmax(l2.p1.x, l2.p2.x) &&
            y >= fmin(l1.p1.y, l1.p2.y) && y <= fmax(l1.p1.y, l1.p2.y) &&
            y >= fmin(l2.p1.y, l2.p2.y) && y <= fmax(l2.p1.y, l2.p2.y)) {
            return 1; // Intersection occurs
        }
        return 0; // Intersection does not occur
    }
}

// Function to print a point
void printPoint(Point p) {
    printf("Point(%.2f, %.2f)", p.x, p.y);
}

// Function to print a line segment
void printLineSegment(LineSegment l) {
    printf("Line Segment: ");
    printPoint(l.p1);
    printf(" to ");
    printPoint(l.p2);
    printf("\n");
}