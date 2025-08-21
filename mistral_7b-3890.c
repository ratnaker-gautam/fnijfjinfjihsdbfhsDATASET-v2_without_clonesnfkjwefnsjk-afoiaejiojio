//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: careful
#include <stdio.h>
#include <math.h>

#define MAX 100

typedef struct {
    double x, y;
} Point;

// Euclidean GCD algorithm
int gcd(int a, int b) {
    while (b) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

// Distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

int main() {
    Point p1, p2;
    double m, b;
    int x1, y1, x2, y2;

    // Input points
    printf("Enter the coordinates of point 1 (x, y): ");
    scanf("%d%d", &x1, &y1);
    p1.x = x1;
    p1.y = y1;

    printf("Enter the coordinates of point 2 (x, y): ");
    scanf("%d%d", &x2, &y2);
    p2.x = x2;
    p2.y = y2;

    // Check if points are on the same vertical line
    if (p1.x == p2.x) {
        printf("Error: Points (%d, %d) and (%d, %d) lie on the same vertical line.\n", p1.x, p1.y, x2, y2);
        return 1;
    }

    // Calculate GCD and slope
    int g = gcd(abs(x1 - x2), abs(y1 - y2));
    m = ((double)(y1 - y2)) / ((double)(x1 - x2));
    b = y1 - m * x1;

    // Print result
    printf("The line passing through points (%d, %d) and (%d, %d) has the equation y = %gx + %g.\n", x1, y1, x2, y2, m, b);

    // Check if the two points are on the line
    double dist = distance(p1, (Point){x2, m * x2 + b});
    if (dist < 0.001)
        printf("The points are almost on the line.\n");
    else
        printf("The points (%d, %d) and the line do not intersect.\n", x2, y2);

    return 0;
}