//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    int n;
    double a, b, c, s;
    int i, j, k;
    struct point {
        double x;
        double y;
    };
    struct point p[10000];

    // Create random points
    srand(time(NULL));
    for (i = 0; i < 10000; i++) {
        a = rand() % 1000;
        b = rand() % 1000;
        p[i].x = a;
        p[i].y = b;
    }

    // Sort points by x-coordinate
    for (i = 0; i < 10000 - 1; i++) {
        for (j = i + 1; j < 10000; j++) {
            if (p[i].x > p[j].x) {
                struct point temp;
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Determine convex hull
    for (i = 0; i < 10000; i++) {
        if (p[i].x < 0) {
            p[i].x += 1000;
        }
    }
    n = 0;
    p[n].x = p[0].x;
    p[n].y = p[0].y;
    n++;
    for (i = 1; i < 10000; i++) {
        while (n >= 2 && (p[i].y - p[n - 2].y) * (p[i].x - p[n - 1].x) <= (p[n - 1].y - p[n - 2].y) * (p[i].x - p[n - 2].x)) {
            n--;
        }
        p[n].x = p[i].x;
        p[n].y = p[i].y;
        n++;
    }

    // Print convex hull
    printf("Convex hull:\n");
    for (i = 0; i < n; i++) {
        printf("%d: (%d, %d)\n", i + 1, p[i].x, p[i].y);
    }

    return 0;
}