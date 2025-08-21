//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double calculateArea(Point a, Point b, Point c) {
    return fabs((a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2.0);
}

void inputPoints(Point *points, int *count) {
    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", count);
    if (*count > MAX_POINTS) {
        printf("Limit exceeded. Setting count to %d.\n", MAX_POINTS);
        *count = MAX_POINTS;
    }

    for (int i = 0; i < *count; i++) {
        printf("Enter coordinates of point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

void findClosestPair(Point *points, int count) {
    double minDistance = calculateDistance(points[0], points[1]);
    Point closestPair[2] = {points[0], points[1]};

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            double distance = calculateDistance(points[i], points[j]);
            if (distance < minDistance) {
                minDistance = distance;
                closestPair[0] = points[i];
                closestPair[1] = points[j];
            }
        }
    }

    printf("Closest pair of points: (%.2lf, %.2lf) and (%.2lf, %.2lf) with distance %.2lf\n",
           closestPair[0].x, closestPair[0].y, closestPair[1].x, closestPair[1].y, minDistance);
}

void calculateTriangleArea(Point *points, int count) {
    if (count < 3) {
        printf("Need at least 3 points to form a triangle.\n");
        return;
    }

    double totalArea = 0.0;
    for (int i = 0; i < count - 2; i++) {
        totalArea += calculateArea(points[0], points[i + 1], points[i + 2]);
    }

    printf("Total area of triangles formed with first point as vertex: %.2lf\n", totalArea);
}

int main() {
    Point points[MAX_POINTS];
    int count = 0;

    inputPoints(points, &count);
    findClosestPair(points, count);
    calculateTriangleArea(points, count);

    return 0;
}