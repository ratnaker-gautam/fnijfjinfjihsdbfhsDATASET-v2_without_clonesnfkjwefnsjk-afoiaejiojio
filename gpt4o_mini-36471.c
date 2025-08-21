//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point *points;
    int size;
} Polygon;

// Function prototypes
Polygon* createPolygon(int size);
void addPoint(Polygon *polygon, int index, double x, double y);
void freePolygon(Polygon *polygon);
double calculateArea(Polygon *polygon);
double calculatePerimeter(Polygon *polygon);
void displayPolygon(Polygon *polygon);
double degreesToRadians(double degrees);
double calculateDistance(Point a, Point b);

int main() {
    int numPoints;
    
    printf("Enter the number of points in the polygon: ");
    scanf("%d", &numPoints);
    
    Polygon *polygon = createPolygon(numPoints);
    
    for (int i = 0; i < numPoints; i++) {
        double x, y;
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%lf %lf", &x, &y);
        addPoint(polygon, i, x, y);
    }
    
    displayPolygon(polygon);
    
    double area = calculateArea(polygon);
    double perimeter = calculatePerimeter(polygon);
    
    printf("Area of the polygon: %.2lf\n", area);
    printf("Perimeter of the polygon: %.2lf\n", perimeter);
    
    freePolygon(polygon);
    return 0;
}

// Create a polygon with a given number of points
Polygon* createPolygon(int size) {
    Polygon *polygon = (Polygon *)malloc(sizeof(Polygon));
    polygon->size = size;
    polygon->points = (Point *)malloc(size * sizeof(Point));
    return polygon;
}

// Add a point to the polygon
void addPoint(Polygon *polygon, int index, double x, double y) {
    if (index >= 0 && index < polygon->size) {
        polygon->points[index].x = x;
        polygon->points[index].y = y;
    } else {
        fprintf(stderr, "Index out of bounds while adding point.\n");
        exit(EXIT_FAILURE);
    }
}

// Free memory allocated for the polygon
void freePolygon(Polygon *polygon) {
    if (polygon != NULL) {
        free(polygon->points);
        free(polygon);
    }
}

// Calculate the area of the polygon using the Shoelace formula
double calculateArea(Polygon *polygon) {
    double area = 0.0;
    for (int i = 0; i < polygon->size; i++) {
        int j = (i + 1) % polygon->size; // Wrap around to the first point
        area += (polygon->points[i].x * polygon->points[j].y) - (polygon->points[j].x * polygon->points[i].y);
    }
    return fabs(area) / 2.0;
}

// Calculate the perimeter of the polygon
double calculatePerimeter(Polygon *polygon) {
    double perimeter = 0.0;
    for (int i = 0; i < polygon->size; i++) {
        int j = (i + 1) % polygon->size; // Wrap around to the first point
        perimeter += calculateDistance(polygon->points[i], polygon->points[j]);
    }
    return perimeter;
}

// Display the coordinates of the polygon
void displayPolygon(Polygon *polygon) {
    printf("Coordinates of the polygon:\n");
    for (int i = 0; i < polygon->size; i++) {
        printf("Point %d: (%.2lf, %.2lf)\n", i + 1, polygon->points[i].x, polygon->points[i].y);
    }
}

// Calculate the distance between two points
double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}