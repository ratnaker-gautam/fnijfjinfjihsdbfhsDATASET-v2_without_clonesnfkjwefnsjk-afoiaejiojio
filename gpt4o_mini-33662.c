//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define PI 3.14159265

typedef struct {
    double x;
    double y;
} Point;

void inputPoints(Point points[], int n) {
    printf("Enter the coordinates of %d points (x y format):\n", n);
    for (int i = 0; i < n; i++) {
        printf("Point %d: ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double calculatePerimeter(Point points[], int n) {
    double perimeter = 0.0;
    for (int i = 0; i < n; i++) {
        perimeter += distance(points[i], points[(i + 1) % n]);
    }
    return perimeter;
}

double calculateArea(Point points[], int n) {
    double area = 0.0;
    for (int i = 0; i < n; i++) {
        area += (points[i].x * points[(i + 1) % n].y) - (points[(i + 1) % n].x * points[i].y);
    }
    return fabs(area) / 2.0;
}

void rotatePoints(Point points[], int n, double angle) {
    double radians = angle * (PI / 180.0);
    double cosine = cos(radians);
    double sine = sin(radians);
    for (int i = 0; i < n; i++) {
        double x_new = points[i].x * cosine - points[i].y * sine;
        double y_new = points[i].x * sine + points[i].y * cosine;
        points[i].x = x_new;
        points[i].y = y_new;
    }
}

void printPoints(Point points[], int n) {
    printf("Points:\n");
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
}

int main() {
    Point points[MAX_POINTS];
    int n;
    double angle;

    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &n);

    if (n < 3 || n > MAX_POINTS) {
        printf("Please enter a number of points between 3 and %d.\n", MAX_POINTS);
        return 1;
    }

    inputPoints(points, n);
    printPoints(points, n);
    
    double perimeter = calculatePerimeter(points, n);
    double area = calculateArea(points, n);

    printf("Perimeter of the polygon: %.2f\n", perimeter);
    printf("Area of the polygon: %.2f\n", area);

    printf("Enter the angle (in degrees) to rotate the polygon: ");
    scanf("%lf", &angle);
    
    rotatePoints(points, n, angle);
    
    printf("After rotation by %.2f degrees:\n", angle);
    printPoints(points, n);

    return 0;
}