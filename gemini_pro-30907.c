//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define a line segment
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to create a new point
Point* createPoint(double x, double y) {
    Point* point = malloc(sizeof(Point));
    point->x = x;
    point->y = y;
    return point;
}

// Function to create a new line segment
LineSegment* createLineSegment(Point* p1, Point* p2) {
    LineSegment* lineSegment = malloc(sizeof(LineSegment));
    lineSegment->p1 = *p1;
    lineSegment->p2 = *p2;
    return lineSegment;
}

// Function to check if two points are equal
int arePointsEqual(Point* p1, Point* p2) {
    return p1->x == p2->x && p1->y == p2->y;
}

// Function to check if two line segments are equal
int areLineSegmentsEqual(LineSegment* ls1, LineSegment* ls2) {
    return arePointsEqual(&ls1->p1, &ls2->p1) && arePointsEqual(&ls1->p2, &ls2->p2);
}

// Function to calculate the distance between two points
double distanceBetweenPoints(Point* p1, Point* p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

// Function to calculate the length of a line segment
double lengthOfLineSegment(LineSegment* ls) {
    return distanceBetweenPoints(&ls->p1, &ls->p2);
}

// Function to check if a point is on a line segment
int isPointOnLineSegment(Point* p, LineSegment* ls) {
    // Check if the point is on the line formed by the line segment
    double dx = ls->p2.x - ls->p1.x;
    double dy = ls->p2.y - ls->p1.y;
    double t = ((p->x - ls->p1.x) * dx + (p->y - ls->p1.y) * dy) / (dx * dx + dy * dy);
    if (t < 0.0 || t > 1.0) {
        return 0;
    }

    // Check if the point is within the bounds of the line segment
    double x = ls->p1.x + t * dx;
    double y = ls->p1.y + t * dy;
    return fabs(x - p->x) < 1e-6 && fabs(y - p->y) < 1e-6;
}

// Function to check if two line segments intersect
int doLineSegmentsIntersect(LineSegment* ls1, LineSegment* ls2) {
    // Check if the line segments are parallel
    double dx1 = ls1->p2.x - ls1->p1.x;
    double dy1 = ls1->p2.y - ls1->p1.y;
    double dx2 = ls2->p2.x - ls2->p1.x;
    double dy2 = ls2->p2.y - ls2->p1.y;
    if (dx1 * dy2 - dy1 * dx2 == 0.0) {
        return 0;
    }

    // Calculate the intersection point
    double t1 = ((ls2->p1.x - ls1->p1.x) * dy2 - (ls2->p1.y - ls1->p1.y) * dx2) / (dx1 * dy2 - dy1 * dx2);
    double t2 = ((ls1->p1.x - ls2->p1.x) * dy1 - (ls1->p1.y - ls2->p1.y) * dx1) / (dx2 * dy1 - dy2 * dx1);

    // Check if the intersection point is on both line segments
    return t1 >= 0.0 && t1 <= 1.0 && t2 >= 0.0 && t2 <= 1.0;
}

// Function to find the intersection point of two line segments
Point* intersectionPointOfLineSegments(LineSegment* ls1, LineSegment* ls2) {
    // Check if the line segments intersect
    if (!doLineSegmentsIntersect(ls1, ls2)) {
        return NULL;
    }

    // Calculate the intersection point
    double dx1 = ls1->p2.x - ls1->p1.x;
    double dy1 = ls1->p2.y - ls1->p1.y;
    double dx2 = ls2->p2.x - ls2->p1.x;
    double dy2 = ls2->p2.y - ls2->p1.y;
    double t1 = ((ls2->p1.x - ls1->p1.x) * dy2 - (ls2->p1.y - ls1->p1.y) * dx2) / (dx1 * dy2 - dy1 * dx2);
    double x = ls1->p1.x + t1 * dx1;
    double y = ls1->p1.y + t1 * dy1;

    // Return the intersection point
    return createPoint(x, y);
}

// Function to test the geometric algorithms
int main() {
    // Create two points
    Point* p1 = createPoint(0.0, 0.0);
    Point* p2 = createPoint(1.0, 1.0);

    // Create two line segments
    LineSegment* ls1 = createLineSegment(p1, p2);
    LineSegment* ls2 = createLineSegment(createPoint(0.5, 0.5), createPoint(1.5, 1.5));

    // Check if the two points are equal
    printf("Are the two points equal? %s\n", arePointsEqual(p1, p2) ? "Yes" : "No");

    // Check if the two line segments are equal
    printf("Are the two line segments equal? %s\n", areLineSegmentsEqual(ls1, ls2) ? "Yes" : "No");

    // Calculate the distance between the two points
    printf("The distance between the two points is: %f\n", distanceBetweenPoints(p1, p2));

    // Calculate the length of the line segment
    printf("The length of the line segment is: %f\n", lengthOfLineSegment(ls1));

    // Check if a point is on a line segment
    printf("Is the point (0.5, 0.5) on the line segment? %s\n", isPointOnLineSegment(createPoint(0.5, 0.5), ls1) ? "Yes" : "No");

    // Check if two line segments intersect
    printf("Do the two line segments intersect? %s\n", doLineSegmentsIntersect(ls1, ls2) ? "Yes" : "No");

    // Find the intersection point of two line segments
    Point* intersectionPoint = intersectionPointOfLineSegments(ls1, ls2);
    if (intersectionPoint != NULL) {
        printf("The intersection point of the two line segments is: (%f, %f)\n", intersectionPoint->x, intersectionPoint->y);
    } else {
        printf("The two line segments do not intersect.\n");
    }

    // Free the allocated memory
    free(p1);
    free(p2);
    free(ls1);
    free(ls2);
    free(intersectionPoint);

    return 0;
}