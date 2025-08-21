//Falcon2-11B DATASET v1.0 Category: Geometric algorithms ; Style: puzzling
#include <stdio.h>
#include <math.h>

// Function to find the distance between two points
double distance(int x1, int y1, int x2, int y2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

// Function to find the intersection point of two lines
int intersection(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4) {
    double a1, a2, b1, b2, c1, c2, det, t;

    // Calculate the coefficients
    a1 = y1 - y2;
    a2 = x1 - x2;
    b1 = y3 - y4;
    b2 = x3 - x4;
    c1 = -a1 * x3 + a2 * x4 + x1;
    c2 = -a1 * y3 + a2 * y4 + y1;
    det = b1 * c2 - b2 * c1;

    // Check if the lines are parallel or intersect
    if (det == 0) {
        printf("The lines are parallel.\n");
        return 0;
    }

    t = (-b2 * y1 + b1 * y2 + c1 * x1 - c2 * x2) / det;

    if (t < 0 || t > 1) {
        printf("The lines do not intersect.\n");
        return 0;
    }

    return t;
}

int main() {
    int x1, y1, x2, y2, x3, y3, x4, y4;

    printf("Enter the coordinates of point 1: ");
    scanf("%d %d", &x1, &y1);
    printf("Enter the coordinates of point 2: ");
    scanf("%d %d", &x2, &y2);
    printf("Enter the coordinates of point 3: ");
    scanf("%d %d", &x3, &y3);
    printf("Enter the coordinates of point 4: ");
    scanf("%d %d", &x4, &y4);

    double distance1 = distance(x1, y1, x2, y2);
    double distance2 = distance(x3, y3, x4, y4);

    double t = intersection(x1, y1, x2, y2, x3, y3, x4, y4);
    if (t!= 0) {
        double x = x1 + (x2 - x1) * t;
        double y = y1 + (y2 - y1) * t;
        printf("The intersection point is (%d, %d).\n", (int)x, (int)y);
    } else {
        printf("The lines do not intersect.\n");
    }

    printf("The distance between point 1 and point 2 is %.2f.\n", distance1);
    printf("The distance between point 3 and point 4 is %.2f.\n", distance2);

    return 0;
}