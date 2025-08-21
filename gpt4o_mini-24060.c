//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} PointCloud;

void addPoint(PointCloud *cloud, double x, double y) {
    if (cloud->count < MAX_POINTS) {
        cloud->points[cloud->count].x = x;
        cloud->points[cloud->count].y = y;
        cloud->count++;
    } else {
        printf("Maximum points reached!\n");
    }
}

double euclideanDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void findNearestNeighbors(PointCloud *cloud, int index) {
    if (index < 0 || index >= cloud->count) {
        printf("Index out of bounds!\n");
        return;
    }

    Point target = cloud->points[index];
    printf("Nearest neighbors to Point(%.2f, %.2f):\n", target.x, target.y);

    for (int i = 0; i < cloud->count; i++) {
        if (i != index) {
            double distance = euclideanDistance(target, cloud->points[i]);
            printf("Point(%.2f, %.2f) at distance %.2f\n", cloud->points[i].x, cloud->points[i].y, distance);
        }
    }
}

void computeConvexHull(PointCloud *cloud) {
    if (cloud->count < 3) {
        printf("Convex hull not possible with less than 3 points.\n");
        return;
    }

    int hull[MAX_POINTS];
    int hullCount = 0;

    // Find the leftmost point
    int leftmost = 0;
    for (int i = 1; i < cloud->count; i++) {
        if (cloud->points[i].x < cloud->points[leftmost].x) {
            leftmost = i;
        }
    }

    int current = leftmost;
    do {
        hull[hullCount++] = current;

        // Find the next point in the hull
        int next = (current + 1) % cloud->count;
        for (int i = 0; i < cloud->count; i++) {
            double cross = (cloud->points[next].y - cloud->points[current].y) * 
                           (cloud->points[i].x - cloud->points[current].x) -
                           (cloud->points[next].x - cloud->points[current].x) * 
                           (cloud->points[i].y - cloud->points[current].y);
            if (cross < 0) {
                next = i;
            }
        }
        current = next;
    } while (current != leftmost);

    // Print the convex hull points
    printf("Convex Hull:\n");
    for (int i = 0; i < hullCount; i++) {
        printf("Point(%.2f, %.2f)\n", cloud->points[hull[i]].x, cloud->points[hull[i]].y);
    }
}

void printPoints(PointCloud *cloud) {
    printf("Points in PointCloud:\n");
    for (int i = 0; i < cloud->count; i++) {
        printf("Point(%.2f, %.2f)\n", cloud->points[i].x, cloud->points[i].y);
    }
}

int main() {
    PointCloud cloud;
    cloud.count = 0;

    // Sample points
    addPoint(&cloud, 0, 0);
    addPoint(&cloud, 1, 1);
    addPoint(&cloud, 0, 2);
    addPoint(&cloud, 2, 2);
    addPoint(&cloud, 3, 1);
    addPoint(&cloud, 2, 0);
    
    printPoints(&cloud);
    findNearestNeighbors(&cloud, 2);
    computeConvexHull(&cloud);

    return 0;
}