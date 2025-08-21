//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: puzzling
#include <stdio.h>
#include <math.h>

#define MAX_INTERSECTIONS 2

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

// Function to check if two circles intersect
int findCircleIntersections(Circle c1, Circle c2, Point *intersectionPoints) {
    double d = sqrt(pow(c2.center.x - c1.center.x, 2) + pow(c2.center.y - c1.center.y, 2));

    // Circles are too far apart or one is contained within the other
    if (d > (c1.radius + c2.radius) || d < fabs(c1.radius - c2.radius)) {
        return 0;  // No intersection
    }

    // Calculate intersection points
    double a = (pow(c1.radius, 2) - pow(c2.radius, 2) + pow(d, 2)) / (2 * d);
    double h = sqrt(pow(c1.radius, 2) - pow(a, 2));
    Point p2;
    p2.x = c1.center.x + (a * (c2.center.x - c1.center.x) / d);
    p2.y = c1.center.y + (a * (c2.center.y - c1.center.y) / d);

    intersectionPoints[0].x = p2.x + (h * (c2.center.y - c1.center.y) / d);
    intersectionPoints[0].y = p2.y - (h * (c2.center.x - c1.center.x) / d);

    intersectionPoints[1].x = p2.x - (h * (c2.center.y - c1.center.y) / d);
    intersectionPoints[1].y = p2.y + (h * (c2.center.x - c1.center.x) / d);

    return (d == (c1.radius + c2.radius)) ? 1 : MAX_INTERSECTIONS; // Return number of intersection points
}

// Main function to execute the program
int main() {
    printf("Welcome to the Circle Intersection Finder!\n");
    
    Circle circle1, circle2;
    Point intersectionPoints[MAX_INTERSECTIONS];

    // Get input for the first circle
    printf("Enter the center coordinates (x y) and radius of Circle 1: ");
    scanf("%lf %lf %lf", &circle1.center.x, &circle1.center.y, &circle1.radius);

    // Get input for the second circle
    printf("Enter the center coordinates (x y) and radius of Circle 2: ");
    scanf("%lf %lf %lf", &circle2.center.x, &circle2.center.y, &circle2.radius);

    // Find intersections
    int intersections = findCircleIntersections(circle1, circle2, intersectionPoints);

    // Output results
    if (intersections == 0) {
        printf("Alas! The circles do not intersect!\n");
    } else if (intersections == 1) {
        printf("Eureka! The circles touch at one point:\n");
        printf("Intersection Point: (%.2f, %.2f)\n", intersectionPoints[0].x, intersectionPoints[0].y);
    } else {
        printf("Hooray! The circles intersect at two points:\n");
        printf("Intersection Point 1: (%.2f, %.2f)\n", intersectionPoints[0].x, intersectionPoints[0].y);
        printf("Intersection Point 2: (%.2f, %.2f)\n", intersectionPoints[1].x, intersectionPoints[1].y);
    }

    printf("Thank you for using the Circle Intersection Finder! Goodbye!\n");
    return 0;
}