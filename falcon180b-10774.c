//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000

typedef struct {
    int x;
    int y;
} Point;

int main() {
    int n;
    Point points[MAX_POINTS];
    int i, j;
    double slope, intercept, distance, midpoint_x, midpoint_y;

    // Read in number of points
    printf("Enter the number of points: ");
    scanf("%d", &n);

    // Read in coordinates of points
    printf("Enter the coordinates of each point (x1 y1 x2 y2...):\n");
    for (i = 0; i < n; i++) {
        scanf("%d %d", &points[i].x, &points[i].y);
    }

    // Calculate the slope and intercept of the line formed by the points
    slope = (double)points[0].y - points[1].y;
    intercept = points[0].y - slope * points[0].x;

    // Calculate the distance between each point and the line
    for (i = 0; i < n; i++) {
        distance = fabs((double)points[i].y - slope * points[i].x - intercept) / sqrt(pow(points[i].x - points[0].x, 2) + pow(points[i].y - points[0].y, 2));
        if (distance < 0.1) {
            printf("The point (%d, %d) is on the line.\n", points[i].x, points[i].y);
        } else {
            printf("The point (%d, %d) is %.2f units away from the line.\n", points[i].x, points[i].y, distance);
        }
    }

    // Calculate the midpoint of the line
    midpoint_x = (points[0].x + points[1].x) / 2;
    midpoint_y = (points[0].y + points[1].y) / 2;

    // Calculate the distance between each point and the midpoint
    for (i = 0; i < n; i++) {
        distance = sqrt(pow(midpoint_x - points[i].x, 2) + pow(midpoint_y - points[i].y, 2));
        printf("The point (%d, %d) is %.2f units away from the midpoint (%d, %d).\n", points[i].x, points[i].y, distance, midpoint_x, midpoint_y);
    }

    return 0;
}