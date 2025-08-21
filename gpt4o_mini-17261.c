//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to calculate the area of a triangle given three points
double triangleArea(Point a, Point b, Point c) {
    return fabs((a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2.0);
}

// Function to determine if a point is inside a triangle
int isPointInTriangle(Point p, Point a, Point b, Point c) {
    double areaABC = triangleArea(a, b, c);
    double areaABP = triangleArea(a, b, p);
    double areaBCP = triangleArea(b, c, p);
    double areaCAP = triangleArea(c, a, p);

    // Check if areas sum up to the area of triangle ABC
    return fabs(areaABC - (areaABP + areaBCP + areaCAP)) < 1e-6;
}

// A function to display a gratitude message
void displayGratitude() {
    printf("Thank you for exploring geometric algorithms with us!\n");
    printf("We appreciate your curiosity and passion for programming.\n");
}

// Function to read points from the user
void inputPoints(Point* p1, Point* p2, Point* p3, Point* testPoint) {
    printf("Enter coordinates for Point A (x y): ");
    scanf("%lf %lf", &p1->x, &p1->y);
    
    printf("Enter coordinates for Point B (x y): ");
    scanf("%lf %lf", &p2->x, &p2->y);
    
    printf("Enter coordinates for Point C (x y): ");
    scanf("%lf %lf", &p3->x, &p3->y);
    
    printf("Enter coordinates for the test Point (x y): ");
    scanf("%lf %lf", &testPoint->x, &testPoint->y);
}

int main() {
    Point p1, p2, p3, testPoint;
    
    displayGratitude();
    
    inputPoints(&p1, &p2, &p3, &testPoint);

    // Calculate the distances between points
    double ab = distance(p1, p2);
    double bc = distance(p2, p3);
    double ca = distance(p3, p1);
    
    printf("\nDistance between Point A and Point B: %.2f\n", ab);
    printf("Distance between Point B and Point C: %.2f\n", bc);
    printf("Distance between Point C and Point A: %.2f\n", ca);

    // Calculate the area of the triangle formed by A, B, and C
    double area = triangleArea(p1, p2, p3);
    printf("Area of Triangle ABC: %.2f\n", area);

    // Check if the test point is inside the triangle
    if (isPointInTriangle(testPoint, p1, p2, p3)) {
        printf("The test point is inside the triangle ABC.\n");
    } else {
        printf("The test point is outside the triangle ABC.\n");
    }

    printf("\nWe hope you enjoyed this geometric exploration!\n");
    return 0;
}