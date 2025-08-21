//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Welcome to 221B Baker Street, dear Watson. Today, we embark on a perplexing geometric escapade.

typedef struct {
    double x;
    double y;
} Point;

// Elementary deductive powers, Watson.
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// A keen eye for angles, dear friend.
double angle(Point p1, Point p2, Point p3) {
    double a = distance(p1, p2);
    double b = distance(p1, p3);
    double c = distance(p2, p3);
    return acos((pow(b, 2) + pow(c, 2) - pow(a, 2)) / (2 * b * c));
}

// A matter of simple triangulation, my dear Watson.
Point centroid(Point p1, Point p2, Point p3) {
    Point centroid;
    centroid.x = (p1.x + p2.x + p3.x) / 3;
    centroid.y = (p1.y + p2.y + p3.y) / 3;
    return centroid;
}

// The intricacies of convexity, Watson.
int isConvex(Point p1, Point p2, Point p3) {
    double angle1 = angle(p1, p2, p3);
    double angle2 = angle(p2, p3, p1);
    double angle3 = angle(p3, p1, p2);
    return (angle1 + angle2 + angle3) < M_PI;
}

// The case of the missing line, Watson.
double lineIntersectX(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4) {
    double denominator = ((x1 - x2) * (y3 - y4)) - ((y1 - y2) * (x3 - x4));
    if (denominator == 0) return -999;  // Lines are parallel
    double numerator = ((x1 * y2 - y1 * x2) * (x3 - x4)) - ((x1 - x2) * (x3 * y4 - y3 * x4));
    return numerator / denominator;
}

// The curious case of the vanishing point, Watson.
Point vanishingPoint(Point p1, Point p2, Point p3) {
    Point vanishingPoint;
    double x1 = p1.x, y1 = p1.y, x2 = p2.x, y2 = p2.y, x3 = p3.x, y3 = p3.y;
    double line1X = lineIntersectX(x1, y1, x2, y2, x3, y3, x3 + 1, y3);
    double line2X = lineIntersectX(x1, y1, x2, y2, x3, y3, x3, y3 + 1);
    vanishingPoint.x = (line1X != -999) ? line1X : line2X;
    double line1Y = (line1X != -999) ? (y3 - y1) / (x3 - x1) * (vanishingPoint.x - x1) + y1 : (y3 - y1) / (x3 - x1) * (vanishingPoint.x - x1) + y1;
    double line2Y = (line2X != -999) ? (y3 - y1) / (x3 - x1) * (vanishingPoint.x - x1) + y1 : (y3 - y1) / (x3 - x1) * (vanishingPoint.x - x1) + y1;
    vanishingPoint.y = (line1Y != -999) ? line1Y : line2Y;
    return vanishingPoint;
}

// And now, Watson, the grand finale.
int main() {
    printf("Elementarily, my dear Watson.\n");
    Point p1 = { 1, 2 };
    Point p2 = { 4, 6 };
    Point p3 = { 7, 3 };
    printf("The distance between p1 and p2 is %f.\n", distance(p1, p2));
    printf("The angle between p1, p2, and p3 is %f degrees.\n", angle(p1, p2, p3) * 180 / M_PI);
    printf("The centroid of p1, p2, and p3 is (%f, %f).\n", centroid(p1, p2, p3).x, centroid(p1, p2, p3).y);
    printf("Is the triangle formed by p1, p2, and p3 convex? %s\n", isConvex(p1, p2, p3) ? "Yes" : "No");
    printf("The x-coordinate of the intersection point between the lines (p1, p2) and (p3, p4) is %f.\n", lineIntersectX(p1.x, p1.y, p2.x, p2.y, p3.x, p3.y, p3.x + 1, p3.y + 1));
    printf("The vanishing point of the lines (p1, p2), (p1, p3), and (p2, p3) is (%f, %f).\n", vanishingPoint(p1, p2, p3).x, vanishingPoint(p1, p2, p3).y);
    return 0;
}