//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: creative
#include <stdio.h>
#include <math.h>

// Define a constant for PI
#define PI 3.14159265358979323846

// Structure to represent a Point
typedef struct {
    double x;
    double y;
} Point;

// Structure to represent a Circle
typedef struct {
    Point center;
    double radius;
} Circle;

// Structure to represent a Rectangle
typedef struct {
    Point bottomLeft;
    double width;
    double height;
} Rectangle;

// Structure to represent a Triangle
typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

// Function to calculate the area of a Circle
double circleArea(Circle c) {
    return PI * c.radius * c.radius;
}

// Function to calculate the area of a Rectangle
double rectangleArea(Rectangle r) {
    return r.width * r.height;
}

// Function to calculate the area of a Triangle using Heron's formula
double triangleArea(Triangle t) {
    double a = sqrt(pow(t.a.x - t.b.x, 2) + pow(t.a.y - t.b.y, 2));
    double b = sqrt(pow(t.b.x - t.c.x, 2) + pow(t.b.y - t.c.y, 2));
    double c = sqrt(pow(t.a.x - t.c.x, 2) + pow(t.a.y - t.c.y, 2));

    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Function to check if a point is inside a Circle
int isPointInCircle(Point p, Circle c) {
    double distanceSquared = (p.x - c.center.x) * (p.x - c.center.x) + (p.y - c.center.y) * (p.y - c.center.y);
    return distanceSquared <= (c.radius * c.radius);
}

// Function to check if a point is inside a Rectangle
int isPointInRectangle(Point p, Rectangle r) {
    return (p.x >= r.bottomLeft.x && p.x <= r.bottomLeft.x + r.width &&
            p.y >= r.bottomLeft.y && p.y <= r.bottomLeft.y + r.height);
}

// Function to check if a point is inside a Triangle using barycentric coordinates
int isPointInTriangle(Point p, Triangle t) {
    double areaOrig = triangleArea(t);
    Triangle t1 = {t.a, t.b, p};
    Triangle t2 = {t.b, t.c, p};
    Triangle t3 = {t.c, t.a, p};

    double area1 = triangleArea(t1);
    double area2 = triangleArea(t2);
    double area3 = triangleArea(t3);

    return fabs(areaOrig - (area1 + area2 + area3)) < 1e-9;
}

// Main function to demonstrate the geometric functionality
int main() {
    Circle circle = {{0, 0}, 5}; // Circle with center at (0,0) and radius 5
    Rectangle rectangle = {{-3, -2}, 6, 4}; // Rectangle with bottom-left (-3,-2), width 6, height 4
    Triangle triangle = {{0, 0}, {4, 0}, {2, 3}}; // Triangle defined by points (0,0), (4,0), (2,3)}

    printf("Area of Circle: %.2f\n", circleArea(circle));
    printf("Area of Rectangle: %.2f\n", rectangleArea(rectangle));
    printf("Area of Triangle: %.2f\n", triangleArea(triangle));

    Point testPoint = {1, 1};

    // Check if the test point is inside the shapes
    printf("\nTesting Point (1, 1):\n");
    printf("Is inside Circle: %s\n", isPointInCircle(testPoint, circle) ? "Yes" : "No");
    printf("Is inside Rectangle: %s\n", isPointInRectangle(testPoint, rectangle) ? "Yes" : "No");
    printf("Is inside Triangle: %s\n", isPointInTriangle(testPoint, triangle) ? "Yes" : "No");

    testPoint.x = 6;
    testPoint.y = 1;

    printf("\nTesting Point (6, 1):\n");
    printf("Is inside Circle: %s\n", isPointInCircle(testPoint, circle) ? "Yes" : "No");
    printf("Is inside Rectangle: %s\n", isPointInRectangle(testPoint, rectangle) ? "Yes" : "No");
    printf("Is inside Triangle: %s\n", isPointInTriangle(testPoint, triangle) ? "Yes" : "No");

    return 0;
}