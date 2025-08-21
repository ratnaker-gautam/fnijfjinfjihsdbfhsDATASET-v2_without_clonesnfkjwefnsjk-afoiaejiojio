//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 1000
#define EPSILON 0.0001

typedef struct {
    double x;
    double y;
} Point;

void drawLine(Point p1, Point p2) {
    printf("%.2lf,%.2lf -> %.2lf,%.2lf\n", p1.x, p2.y, p2.x, p1.y);
}

int main() {
    int i, j, n, iter;
    Point c, z, p;
    double xmin, xmax, ymin, ymax;

    printf("Enter the number of iterations: ");
    scanf("%d", &n);

    printf("Enter the real part of c: ");
    scanf("%lf", &c.x);
    printf("Enter the imaginary part of c: ");
    scanf("%lf", &c.y);

    xmin = c.x - 2.0;
    xmax = c.x + 2.0;
    ymin = c.y - 2.0;
    ymax = c.y + 2.0;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            z.x = xmin + (xmax - xmin) * i / (n - 1);
            z.y = ymin + (ymax - ymin) * j / (n - 1);

            iter = 0;
            p = z;

            while (iter < MAX_ITER && pow(p.x, 2.0) + pow(p.y, 2.0) < 4.0) {
                p.x = pow(p.x, 2.0) - p.y + z.x;
                p.y = 2.0 * p.x * p.y + z.y;
                iter++;
            }

            if (iter == MAX_ITER) {
                drawLine(z, p);
            }
        }
    }

    return 0;
}