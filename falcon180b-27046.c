//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: romantic
#include <stdio.h>
#include <math.h>

// Function to calculate area of a heart
double heartArea(double x, double y) {
    double area = 0;
    for (int i = -x; i <= x; i++) {
        double r = sqrt(pow(i, 2) + pow(y - x, 2));
        area += r * r * M_PI;
    }
    return area;
}

// Function to draw a heart
void drawHeart(double x, double y, double size) {
    int i, j;
    for (i = -x; i <= x; i++) {
        for (j = -y; j <= y; j++) {
            if (i == 0 && j == 0)
                continue;
            double r = sqrt(pow(i, 2) + pow(j - x, 2));
            if (r <= x + size && r >= x - size) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    double x, y, size;

    // Get user input for heart size
    printf("Enter heart size: ");
    scanf("%lf", &size);

    // Calculate heart coordinates
    x = size / 2;
    y = size / 2 - (size / 4) * sqrt(M_PI);

    // Print heart and its area
    printf("\n");
    drawHeart(x, y, size);
    printf("\n");
    printf("Heart area: %.2lf\n", heartArea(x, y));

    return 0;
}