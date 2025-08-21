//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to calculate the area of a triangle given three points using the Shoelace formula
double triangle_area(Point a, Point b, Point c) {
    return fabs((a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2.0);
}

// Function to determine if a point is inside a triangle using barycentric coordinates
int is_point_in_triangle(Point p, Point a, Point b, Point c) {
    double area_abc = triangle_area(a, b, c);
    double area_abp = triangle_area(a, b, p);
    double area_bcp = triangle_area(b, c, p);
    double area_cap = triangle_area(c, a, p);

    // Check if the sum of areas matches the original triangle's area
    return fabs(area_abc - (area_abp + area_bcp + area_cap)) < 1e-9;
}

// Function to compute the centroid of a triangle
Point compute_centroid(Point a, Point b, Point c) {
    Point centroid;
    centroid.x = (a.x + b.x + c.x) / 3.0;
    centroid.y = (a.y + b.y + c.y) / 3.0;
    return centroid;
}

// Function to print the triangle details
void print_triangle_info(Point a, Point b, Point c) {
    printf("Triangle vertices:\n");
    printf("A(%.2f, %.2f)\n", a.x, a.y);
    printf("B(%.2f, %.2f)\n", b.x, b.y);
    printf("C(%.2f, %.2f)\n", c.x, c.y);
    printf("Area: %.2f\n", triangle_area(a, b, c));
    Point centroid = compute_centroid(a, b, c);
    printf("Centroid: C(%.2f, %.2f)\n", centroid.x, centroid.y);
}

// Function to handle user inputs
void input_points(Point *p1, Point *p2, Point *p3) {
    printf("Enter coordinates for triangle vertices:\n");
    
    printf("Point A (x y): ");
    scanf("%lf %lf", &p1->x, &p1->y);
    printf("Point B (x y): ");
    scanf("%lf %lf", &p2->x, &p2->y);
    printf("Point C (x y): ");
    scanf("%lf %lf", &p3->x, &p3->y);
}

// Function to check if a point is inside the triangle
void check_point_in_triangle(Point a, Point b, Point c) {
    Point p;
    printf("Enter point to check (x y): ");
    scanf("%lf %lf", &p.x, &p.y);
    if (is_point_in_triangle(p, a, b, c)) {
        printf("Point (%.2f, %.2f) is inside the triangle.\n", p.x, p.y);
    } else {
        printf("Point (%.2f, %.2f) is outside the triangle.\n", p.x, p.y);
    }
}

int main() {
    Point A, B, C;

    // Input the triangle vertices from the user
    input_points(&A, &B, &C);

    // Print triangle information
    print_triangle_info(A, B, C);

    // Check if a specific point is inside the triangle
    check_point_in_triangle(A, B, C);

    return 0;
}