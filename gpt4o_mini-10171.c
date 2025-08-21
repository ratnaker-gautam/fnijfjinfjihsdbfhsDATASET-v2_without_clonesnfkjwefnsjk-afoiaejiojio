//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} Polygon;

double calculateArea(Polygon *polygon) {
    double area = 0.0;
    int j = polygon->count - 1;

    for (int i = 0; i < polygon->count; i++) {
        area += (polygon->points[j].x + polygon->points[i].x) * (polygon->points[j].y - polygon->points[i].y);
        j = i; // j is previous vertex to i
    }
    return fabs(area) / 2.0;
}

double calculatePerimeter(Polygon *polygon) {
    double perimeter = 0.0;
    
    for (int i = 0; i < polygon->count; i++) {
        int nextIndex = (i + 1) % polygon->count;
        double dx = polygon->points[nextIndex].x - polygon->points[i].x;
        double dy = polygon->points[nextIndex].y - polygon->points[i].y;
        perimeter += sqrt(dx * dx + dy * dy);
    }
    
    return perimeter;
}

void addPoint(Polygon *polygon, double x, double y) {
    if (polygon->count < MAX_POINTS) {
        polygon->points[polygon->count].x = x;
        polygon->points[polygon->count].y = y;
        polygon->count++;
    } else {
        printf("Cannot add more points to the polygon.\n");
    }
}

void printPolygon(Polygon *polygon) {
    printf("Polygon Points:\n");
    for (int i = 0; i < polygon->count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, polygon->points[i].x, polygon->points[i].y);
    }
}

void drawPolygon(Polygon *polygon) {
    printf("Drawing polygon:\n");
    for (int i = 0; i < polygon->count; i++) {
        printf("Line from (%.2f, %.2f) to (%.2f, %.2f)\n",
               polygon->points[i].x,
               polygon->points[i].y,
               polygon->points[(i + 1) % polygon->count].x,
               polygon->points[(i + 1) % polygon->count].y);
    }
}

void createStarPolygon(Polygon *polygon, double centerX, double centerY, double outerRadius, double innerRadius, int points) {
    for (int i = 0; i < points * 2; i++) {
        double angle = i * PI / points;
        double radius = (i % 2 == 0) ? outerRadius : innerRadius;
        addPoint(polygon, centerX + radius * cos(angle), centerY + radius * sin(angle));
    }
}

int main() {
    Polygon polygon;
    polygon.count = 0;

    // Create an experience you won't forget - A star polygon!
    createStarPolygon(&polygon, 0.0, 0.0, 5.0, 2.0, 5);
    
    printPolygon(&polygon);
    
    double area = calculateArea(&polygon);
    double perimeter = calculatePerimeter(&polygon);
    
    printf("Area of the polygon: %.2f\n", area);
    printf("Perimeter of the polygon: %.2f\n", perimeter);
    
    drawPolygon(&polygon);
    
    return 0;
}