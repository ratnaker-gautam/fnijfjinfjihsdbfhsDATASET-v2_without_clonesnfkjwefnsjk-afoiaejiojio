//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to generate fractal image
void fractal(int x1, int y1, int x2, int y2, int depth) {
    int i, j, x, y;
    double xmin = x1, ymin = y1, xmax = x2, ymax = y2;
    double xmid = (xmin + xmax) / 2.0, ymid = (ymin + ymax) / 2.0;
    double dx = (xmax - xmin) / 2.0, dy = (ymax - ymin) / 2.0;
    double xs = xmin - dx, ys = ymin - dy;

    for (i = 0; i < depth; i++) {
        for (j = 0; j < depth; j++) {
            x = xs + i * dx / depth;
            y = ys + j * dy / depth;

            if (x >= xmin && x <= xmax && y >= ymin && y <= ymax) {
                if (distance(x, y, xmid, ymid) <= dx / 2.0) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

int main() {
    int width, height, depth;
    srand(time(NULL));
    printf("Enter the width of the fractal image: ");
    scanf("%d", &width);
    printf("Enter the height of the fractal image: ");
    scanf("%d", &height);
    printf("Enter the depth of the fractal image: ");
    scanf("%d", &depth);

    fractal(0, 0, width - 1, height - 1, depth);

    return 0;
}