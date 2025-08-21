//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int inside_circle(Point p, Circle c) {
    return distance(p, c.center) <= c.radius;
}

int main() {
    int n;
    scanf("%d", &n);
    Point points[n];
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &points[i].x, &points[i].y);
    }
    double min_area = 1e9;
    Circle min_circle;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                Point a = points[i];
                Point b = points[j];
                Point c = points[k];
                double ab = distance(a, b);
                double bc = distance(b, c);
                double ca = distance(c, a);
                double s = (ab + bc + ca) / 2;
                double area = s * s * PI;
                if (area < min_area) {
                    min_area = area;
                    min_circle.center.x = (a.x + b.x + c.x) / 3;
                    min_circle.center.y = (a.y + b.y + c.y) / 3;
                    min_circle.radius = s;
                }
            }
        }
    }
    printf("Minimum area is: %.2f\n", min_area);
    printf("Center coordinates of minimum circle are (%.2f, %.2f)\n", min_circle.center.x, min_circle.center.y);
    printf("Radius of minimum circle is: %.2f\n", min_circle.radius);
    return 0;
}