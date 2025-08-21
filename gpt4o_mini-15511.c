//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 1000
#define PI 3.14159265358979323846

// Structure to hold a point in the Cartesian plane
typedef struct {
    double x;
    double y;
} Point;

// Function prototypes
void generateRandomPoints(Point points[], int count);
double calculateDistance(Point p1, Point p2);
double calculateCircleArea(double radius);
void printPoints(Point points[], int count);
void findDistanceFromOrigin(Point points[], int count);
double angleOfPoint(Point p);
void sortPointsByAngle(Point points[], int count);

// Main Function
int main() {
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    int count;
    
    printf("Enter the number of points to generate (1 - %d): ", MAX_POINTS);
    scanf("%d", &count);
    
    if (count < 1 || count > MAX_POINTS) {
        printf("Invalid number of points. Please enter a number between 1 and %d.\n", MAX_POINTS);
        return 1;
    }

    generateRandomPoints(points, count);
    printPoints(points, count);

    findDistanceFromOrigin(points, count);

    double radius;
    printf("Enter a radius to calculate the area of the circle: ");
    scanf("%lf", &radius);
    double area = calculateCircleArea(radius);
    printf("Area of circle with radius %.2f is: %.2f\n", radius, area);

    sortPointsByAngle(points, count);
    printf("Points sorted by angle from the origin:\n");
    printPoints(points, count);

    return 0;
}

// Function to generate random points
void generateRandomPoints(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        points[i].x = (double)(rand() % 200) - 100; // Random x between -100 and 100
        points[i].y = (double)(rand() % 200) - 100; // Random y between -100 and 100
    }
}

// Function to calculate distance between two points
double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to calculate the area of a circle
double calculateCircleArea(double radius) {
    return PI * radius * radius;
}

// Function to print points
void printPoints(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
}

// Function to find and print distance of each point from the origin
void findDistanceFromOrigin(Point points[], int count) {
    printf("Distances from origin:\n");
    for (int i = 0; i < count; i++) {
        double distance = calculateDistance((Point){0, 0}, points[i]);
        printf("Distance of Point %d from origin: %.2f\n", i + 1, distance);
    }
}

// Function to calculate angle of point from the origin
double angleOfPoint(Point p) {
    return atan2(p.y, p.x) * (180 / PI); // Convert radians to degrees
}

// Function to sort points by angle from the origin
void sortPointsByAngle(Point points[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (angleOfPoint(points[i]) > angleOfPoint(points[j])) {
                // Swap points
                Point temp = points[i];
                points[i] = points[j];
                points[j] = temp;
            }
        }
    }
}