//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int num_points;
} Polygon;

void addPoint(Polygon* poly, double x, double y) {
    if (poly->num_points < MAX_POINTS) {
        poly->points[poly->num_points].x = x;
        poly->points[poly->num_points].y = y;
        poly->num_points++;
    } else {
        printf("Maximum number of points reached!\n");
    }
}

double calculateArea(Polygon* poly) {
    double area = 0;
    int j = poly->num_points - 1;

    for (int i = 0; i < poly->num_points; i++) {
        area += (poly->points[j].x + poly->points[i].x) * (poly->points[j].y - poly->points[i].y);
        j = i;
    }
    return fabs(area) / 2.0;
}

double calculatePerimeter(Polygon* poly) {
    double perimeter = 0;
    for (int i = 0; i < poly->num_points; i++) {
        int next = (i + 1) % poly->num_points;
        perimeter += sqrt(pow(poly->points[next].x - poly->points[i].x, 2) + 
                          pow(poly->points[next].y - poly->points[i].y, 2));
    }
    return perimeter;
}

void displayPolygon(Polygon* poly) {
    printf("Polygon Points:\n");
    for (int i = 0; i < poly->num_points; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, poly->points[i].x, poly->points[i].y);
    }
}

int main() {
    Polygon polygon;
    polygon.num_points = 0;

    // Add points to form a simple quadrilateral (rectangle)
    addPoint(&polygon, 1.0, 1.0);
    addPoint(&polygon, 5.0, 1.0);
    addPoint(&polygon, 5.0, 3.0);
    addPoint(&polygon, 1.0, 3.0);
    
    // Display the polygon
    displayPolygon(&polygon);

    // Calculate and display area
    double area = calculateArea(&polygon);
    printf("Area of the polygon: %.2f\n", area);

    // Calculate and display perimeter
    double perimeter = calculatePerimeter(&polygon);
    printf("Perimeter of the polygon: %.2f\n", perimeter);

    // Allow user to add more points
    char choice;
    do {
        double x, y;
        printf("Do you want to add another point? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'y') {
            printf("Enter the x and y coordinates: ");
            scanf("%lf %lf", &x, &y);
            addPoint(&polygon, x, y);
            displayPolygon(&polygon);
            area = calculateArea(&polygon);
            printf("New Area of the polygon: %.2f\n", area);
            perimeter = calculatePerimeter(&polygon);
            printf("New Perimeter of the polygon: %.2f\n", perimeter);
        }

    } while (choice == 'y');

    printf("Final Polygon:\n");
    displayPolygon(&polygon);
    printf("Final Area: %.2f\n", calculateArea(&polygon));
    printf("Final Perimeter: %.2f\n", calculatePerimeter(&polygon));

    return 0;
}