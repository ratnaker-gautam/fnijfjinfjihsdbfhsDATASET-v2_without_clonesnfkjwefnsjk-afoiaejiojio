//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: curious
// Journey Through the Geometric Cosmos

#include <stdio.h>
#include <math.h>

// Portal to the Cartesian Plane
typedef struct Point {
    double x, y;
} Point;

// Celestial Bodies: Polygon and Circle
typedef struct Polygon {
    Point *vertices;
    int num_vertices;
} Polygon;

typedef struct Circle {
    Point center;
    double radius;
} Circle;

// Cosmic Operations

// Distance Between Two Planets (Points)
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Perimeter of a Boundless Polygon
double polygon_perimeter(Polygon polygon) {
    double perimeter = 0;
    for (int i = 0; i < polygon.num_vertices - 1; i++) {
        perimeter += distance(polygon.vertices[i], polygon.vertices[i + 1]);
    }
    perimeter += distance(polygon.vertices[polygon.num_vertices - 1], polygon.vertices[0]);
    return perimeter;
}

// Circumference of a Heavenly Circle
double circle_circumference(Circle circle) {
    return 2 * M_PI * circle.radius;
}

// Area of a Polygon Under the Celestial Canopy
double polygon_area(Polygon polygon) {
    double area = 0;
    for (int i = 0; i < polygon.num_vertices - 1; i++) {
        area += 0.5 * (polygon.vertices[i].x * polygon.vertices[i + 1].y - polygon.vertices[i].y * polygon.vertices[i + 1].x);
    }
    area += 0.5 * (polygon.vertices[polygon.num_vertices - 1].x * polygon.vertices[0].y - polygon.vertices[polygon.num_vertices - 1].y * polygon.vertices[0].x);
    return fabs(area);
}

// Area of a Circle Inscribed in the Celestial Sphere
double circle_area(Circle circle) {
    return M_PI * pow(circle.radius, 2);
}

// Celestial Harmony: Main Function
int main() {
    // Constructing the Polygon of Stars
    Polygon polygon;
    polygon.num_vertices = 5;
    polygon.vertices = malloc(sizeof(Point) * polygon.num_vertices);
    for (int i = 0; i < polygon.num_vertices; i++) {
        scanf("%lf %lf", &polygon.vertices[i].x, &polygon.vertices[i].y);
    }

    // Crafting the Circle of Dreams
    Circle circle;
    scanf("%lf %lf %lf", &circle.center.x, &circle.center.y, &circle.radius);

    // Unfurling the Celestial Tapestry
    printf("Perimeter of Polygon: %.2lf\n", polygon_perimeter(polygon));
    printf("Circumference of Circle: %.2lf\n", circle_circumference(circle));
    printf("Area of Polygon: %.2lf\n", polygon_area(polygon));
    printf("Area of Circle: %.2lf\n", circle_area(circle));

    // Journey's End: Farewell to the Cosmos
    free(polygon.vertices);
    return 0;
}