//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

void inputPoints(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double perimeter(Point points[], int n) {
    double perim = 0.0;
    for (int i = 0; i < n; i++) {
        perim += distance(points[i], points[(i + 1) % n]);
    }
    return perim;
}

double area(Point points[], int n) {
    double area = 0.0;
    for (int i = 0; i < n; i++) {
        area += (points[i].x * points[(i + 1) % n].y) - (points[(i + 1) % n].x * points[i].y);
    }
    return fabs(area) / 2.0;
}

void displayPolygon(Point points[], int n) {
    printf("Polygon coordinates:\n");
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
}

void convexHull(Point points[], int n) {
    if (n < 3) {
        printf("Convex hull not possible with less than 3 points.\n");
        return;
    }

    int hull[MAX_POINTS];
    int hull_count = 0;

    // Find the leftmost point
    int leftmost = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].x < points[leftmost].x) {
            leftmost = i;
        }
    }

    int p = leftmost;
    do {
        hull[hull_count++] = p;
        int q = (p + 1) % n;  // Next point
        for (int i = 0; i < n; i++) {
            // Check if point i is more counter-clockwise than point q
            double cross_product = (points[q].x - points[p].x) * (points[i].y - points[p].y) - 
                                   (points[i].x - points[p].x) * (points[q].y - points[p].y);
            if (cross_product > 0) {
                q = i;
            }
        }
        p = q;
    } while (p != leftmost);

    printf("Convex hull points:\n");
    for (int i = 0; i < hull_count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[hull[hull_count - i - 1]].x, points[hull[hull_count - i - 1]].y);
    }
}

int main() {
    int n;
    Point points[MAX_POINTS];

    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &n);

    if (n < 3 || n > MAX_POINTS) {
        printf("Invalid number of points. Please enter a number between 3 and %d.\n", MAX_POINTS);
        return 1;
    }

    inputPoints(points, n);

    displayPolygon(points, n);

    double perim = perimeter(points, n);
    double area_val = area(points, n);

    printf("Perimeter of the polygon: %.2f\n", perim);
    printf("Area of the polygon: %.2f\n", area_val);

    convexHull(points, n);

    return 0;
}