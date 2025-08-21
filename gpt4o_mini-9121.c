//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define PI 3.14159265

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} PointCollection;

void addPoint(PointCollection *collection, double x, double y) {
    if (collection->count < MAX_POINTS) {
        collection->points[collection->count].x = x;
        collection->points[collection->count].y = y;
        collection->count++;
    } else {
        printf("Max point limit reached!\n");
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double calculateArea(Point a, Point b, Point c) {
    return fabs((a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2.0);
}

void displayPoints(const PointCollection *collection) {
    printf("Points in the collection:\n");
    for (int i = 0; i < collection->count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, collection->points[i].x, collection->points[i].y);
    }
}

double calculatePerimeter(Point a, Point b, Point c) {
    return calculateDistance(a, b) + calculateDistance(b, c) + calculateDistance(c, a);
}

void drawTriangle(Point a, Point b, Point c) {
    printf("Drawing triangle with vertices at:\n");
    printf("A(%.2f, %.2f)\nB(%.2f, %.2f)\nC(%.2f, %.2f)\n", a.x, a.y, b.x, b.y, c.x, c.y);
    // Here we would typically invoke a graphical library to actually draw the triangle
}

int main() {
    PointCollection collection = {.count = 0};

    // Add points to the collection
    addPoint(&collection, 1.0, 0.0);
    addPoint(&collection, 0.0, 1.0);
    addPoint(&collection, -1.0, 0.0);
    
    // Display all points
    displayPoints(&collection);

    // Calculate area and perimeter of the triangle
    if (collection.count >= 3) {
        Point a = collection.points[0];
        Point b = collection.points[1];
        Point c = collection.points[2];

        double area = calculateArea(a, b, c);
        double perimeter = calculatePerimeter(a, b, c);
        
        printf("Area of the triangle ABC: %.2f\n", area);
        printf("Perimeter of the triangle ABC: %.2f\n", perimeter);

        // Draw the triangle
        drawTriangle(a, b, c);
    } else {
        printf("Not enough points to form a triangle.\n");
    }

    // Calculate the distance between the first two points
    if (collection.count >= 2) {
        double distance = calculateDistance(collection.points[0], collection.points[1]);
        printf("Distance between Point 1 and Point 2: %.2f\n", distance);
    } else {
        printf("Not enough points to calculate distance.\n");
    }

    return 0;
}