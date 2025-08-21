//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x, y;
} Point;

void inputPoints(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Enter point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double perimeter(Point polygon[], int n) {
    double perim = 0.0;
    for (int i = 0; i < n; i++) {
        perim += distance(polygon[i], polygon[(i + 1) % n]);
    }
    return perim;
}

double area(Point polygon[], int n) {
    double area = 0.0;
    for (int i = 0; i < n; i++) {
        area += (polygon[i].x * polygon[(i + 1) % n].y) - (polygon[(i + 1) % n].x * polygon[i].y);
    }
    return fabs(area) / 2.0;
}

int isConvex(Point polygon[], int n) {
    if (n < 4) return 1;  // A triangle is always convex
    int dir = 0;  // Store the direction of the first turn
    for (int i = 0; i < n; i++) {
        double dx1 = polygon[(i + 2) % n].x - polygon[(i + 1) % n].x;
        double dy1 = polygon[(i + 2) % n].y - polygon[(i + 1) % n].y;
        double dx2 = polygon[i].x - polygon[(i + 1) % n].x;
        double dy2 = polygon[i].y - polygon[(i + 1) % n].y;

        double cross = dx1 * dy2 - dy1 * dx2;
        if (cross != 0) {
            if (dir == 0) {
                dir = (cross > 0) ? 1 : -1;
            } else if ((cross > 0 && dir < 0) || (cross < 0 && dir > 0)) {
                return 0;  // Not convex
            }
        }
    }
    return 1; // Convex
}

void printPolygon(Point polygon[], int n) {
    printf("Polygon points:\n");
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%.2lf, %.2lf)\n", i + 1, polygon[i].x, polygon[i].y);
    }
}

int main() {
    int n;
    Point polygon[MAX_POINTS];

    printf("Enter the number of points (3-100): ");
    scanf("%d", &n);
    
    if (n < 3 || n > MAX_POINTS) {
        printf("Invalid number of points. Exiting.\n");
        return 1;
    }

    inputPoints(polygon, n);
    
    printPolygon(polygon, n);
    
    if(isConvex(polygon, n)) {
        printf("The polygon is convex.\n");
    } else {
        printf("The polygon is not convex.\n");
    }

    double perim = perimeter(polygon, n);
    double areaValue = area(polygon, n);
    
    printf("Perimeter of the polygon: %.2lf\n", perim);
    printf("Area of the polygon: %.2lf\n", areaValue);
    
    return 0;
}