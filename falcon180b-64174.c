//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double calculateDistance(double x1, double y1, double x2, double y2);
double calculateArea(double radius);
double calculatePerimeter(double radius);

// Main function
int main() {

    // Variables
    double x1, y1, x2, y2, distance, area, perimeter;

    // Prompt user for coordinates
    printf("Enter the coordinates of the first point (x1, y1): ");
    scanf("%lf %lf", &x1, &y1);

    printf("Enter the coordinates of the second point (x2, y2): ");
    scanf("%lf %lf", &x2, &y2);

    // Calculate distance between two points
    distance = calculateDistance(x1, y1, x2, y2);
    printf("The distance between the two points is %.2lf\n", distance);

    // Calculate area and perimeter of a circle with the distance as radius
    area = calculateArea(distance);
    perimeter = calculatePerimeter(distance);

    printf("The area of the circle is %.2lf\n", area);
    printf("The perimeter of the circle is %.2lf\n", perimeter);

    return 0;
}

// Function to calculate distance between two points
double calculateDistance(double x1, double y1, double x2, double y2) {
    double distance;
    distance = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    return distance;
}

// Function to calculate area of a circle
double calculateArea(double radius) {
    double area;
    area = 3.14159 * pow(radius, 2);
    return area;
}

// Function to calculate perimeter of a circle
double calculatePerimeter(double radius) {
    double perimeter;
    perimeter = 2 * 3.14159 * radius;
    return perimeter;
}