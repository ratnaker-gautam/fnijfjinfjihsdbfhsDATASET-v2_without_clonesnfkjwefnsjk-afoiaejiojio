//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to check if two circles intersect
int intersect(double x1, double y1, double r1, double x2, double y2, double r2) {
    double d = distance(x1, y1, x2, y2);
    if (d <= r1 + r2) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print a circle
void drawCircle(double x, double y, double r) {
    printf("%.2f %.2f %.2f\n", x, y, r);
}

// Function to print the board
void drawBoard(double x1, double y1, double r1, double x2, double y2, double r2) {
    printf("%.2f %.2f %.2f\n", x1, y1, r1);
    printf("%.2f %.2f %.2f\n", x2, y2, r2);
}

int main() {
    // Initialize board with two circles
    double x1 = 0, y1 = 0, r1 = 1;
    double x2 = 3, y2 = 0, r2 = 1;
    drawBoard(x1, y1, r1, x2, y2, r2);

    // Move circles
    x1 += 1;
    y1 += 1;
    drawBoard(x1, y1, r1, x2, y2, r2);

    // Check for intersection
    int intersects = intersect(x1, y1, r1, x2, y2, r2);
    if (intersects) {
        printf("Circles intersect!\n");
    } else {
        printf("Circles do not intersect.\n");
    }

    return 0;
}