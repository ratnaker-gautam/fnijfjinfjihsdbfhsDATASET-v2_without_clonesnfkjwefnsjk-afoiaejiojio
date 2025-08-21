//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: mind-bending
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} Polygon;

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double area(Polygon* polygon) {
    double total = 0;
    for (int i = 0; i < polygon->count; i++) {
        Point p1 = polygon->points[i];
        Point p2 = polygon->points[(i + 1) % polygon->count];
        total += (p1.x * p2.y) - (p2.x * p1.y);
    }
    return fabs(total) / 2.0;
}

double perimeter(Polygon* polygon) {
    double total = 0;
    for (int i = 0; i < polygon->count; i++) {
        total += distance(polygon->points[i], polygon->points[(i + 1) % polygon->count]);
    }
    return total;
}

void inputPolygon(Polygon* polygon) {
    printf("Enter the number of vertices (max %d): ", MAX_POINTS);
    scanf("%d", &polygon->count);
    
    // Ensure the count is valid
    if (polygon->count > MAX_POINTS || polygon->count < 3) {
        printf("Invalid number of vertices. Please enter between 3 and %d.\n", MAX_POINTS);
        polygon->count = 0;
        return;
    }

    for (int i = 0; i < polygon->count; i++) {
        printf("Enter vertex %d (x y): ", i + 1);
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

void displayPolygon(Polygon* polygon) {
    printf("Polygon vertices:\n");
    for (int i = 0; i < polygon->count; i++) {
        printf("(%lf, %lf)\n", polygon->points[i].x, polygon->points[i].y);
    }
}

void rotatePolygon(Polygon* polygon, double angle) {
    double radians = angle * (PI / 180.0);
    double cosine = cos(radians);
    double sine = sin(radians);
    
    for (int i = 0; i < polygon->count; i++) {
        double x_new = polygon->points[i].x * cosine - polygon->points[i].y * sine;
        double y_new = polygon->points[i].x * sine + polygon->points[i].y * cosine;
        polygon->points[i].x = x_new;
        polygon->points[i].y = y_new;
    }
}

void scalePolygon(Polygon* polygon, double scale) {
    for (int i = 0; i < polygon->count; i++) {
        polygon->points[i].x *= scale;
        polygon->points[i].y *= scale;
    }
}

void translatePolygon(Polygon* polygon, double tx, double ty) {
    for (int i = 0; i < polygon->count; i++) {
        polygon->points[i].x += tx;
        polygon->points[i].y += ty;
    }
}

int main() {
    Polygon polygon;
    polygon.count = 0;

    inputPolygon(&polygon);
    
    if (polygon.count == 0) return 1;

    displayPolygon(&polygon);
    
    printf("Area: %lf\n", area(&polygon));
    printf("Perimeter: %lf\n", perimeter(&polygon));

    double angle, scale, tx, ty;
    
    printf("Enter rotation angle (degrees): ");
    scanf("%lf", &angle);
    rotatePolygon(&polygon, angle);
    
    printf("Polygon after rotation:\n");
    displayPolygon(&polygon);
    
    printf("Enter scaling factor: ");
    scanf("%lf", &scale);
    scalePolygon(&polygon, scale);
    
    printf("Polygon after scaling:\n");
    displayPolygon(&polygon);
    
    printf("Enter translation (tx ty): ");
    scanf("%lf %lf", &tx, &ty);
    translatePolygon(&polygon, tx, ty);
    
    printf("Polygon after translation:\n");
    displayPolygon(&polygon);

    return 0;
}