//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: grateful
#include <stdio.h>
#include <math.h>

// Structure to represent a Point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function declarations
double distance(Point a, Point b);
double areaOfTriangle(Point a, Point b, Point c);
void triangleType(Point a, Point b, Point c);

int main() {
    // Gratefully accepting input for the triangle vertices
    Point a, b, c;

    printf("Welcome to the Triangle Area Calculator!\n");
    printf("Please enter the coordinates of vertex A (x y): ");
    if (scanf("%lf %lf", &a.x, &a.y) != 2) {
        printf("Invalid input for point A. Please enter numbers only.\n");
        return 1;
    }

    printf("Please enter the coordinates of vertex B (x y): ");
    if (scanf("%lf %lf", &b.x, &b.y) != 2) {
        printf("Invalid input for point B. Please enter numbers only.\n");
        return 1;
    }

    printf("Please enter the coordinates of vertex C (x y): ");
    if (scanf("%lf %lf", &c.x, &c.y) != 2) {
        printf("Invalid input for point C. Please enter numbers only.\n");
        return 1;
    }

    // Calculating the area of the triangle and displaying it
    double area = areaOfTriangle(a, b, c);
    if (area > 0) {
        printf("The area of the triangle formed by points A, B, and C is: %.2f\n", area);
        triangleType(a, b, c);
    } else {
        printf("The points do not form a valid triangle. Thank you for trying!\n");
    }

    return 0;
}

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to calculate the area of a triangle using the vertices
double areaOfTriangle(Point a, Point b, Point c) {
    // Semi-perimeter
    double sideAB = distance(a, b);
    double sideBC = distance(b, c);
    double sideCA = distance(c, a);
    
    double s = (sideAB + sideBC + sideCA) / 2;

    // Using Heron's formula to calculate area
    return sqrt(s * (s - sideAB) * (s - sideBC) * (s - sideCA));
}

// Function to determine the triangle type based on its sides
void triangleType(Point a, Point b, Point c) {
    double sideAB = distance(a, b);
    double sideBC = distance(b, c);
    double sideCA = distance(c, a);

    // Acknowledging the beauty of triangle classification
    if (sideAB == sideBC && sideBC == sideCA) {
        printf("This triangle is an Equilateral triangle. All sides are equal!\n");
    } else if (sideAB == sideBC || sideBC == sideCA || sideCA == sideAB) {
        printf("This triangle is an Isosceles triangle. Two sides are equal!\n");
    } else {
        printf("This triangle is a Scalene triangle. All sides are different!\n");
    }

    // Thank you for participating in this geometric exploration!
}