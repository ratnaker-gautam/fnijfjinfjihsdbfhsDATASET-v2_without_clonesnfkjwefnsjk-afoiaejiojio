//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

// Custom data structures for representing points and vectors in 2D
typedef struct Point {
    double x;
    double y;
} Point;

typedef struct Vector {
    double dx;
    double dy;
} Vector;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to calculate the dot product of two vectors
double dot_product(Vector v1, Vector v2) {
    return v1.dx * v2.dx + v1.dy * v2.dy;
}

// Function to calculate the cross product of two vectors
double cross_product(Vector v1, Vector v2) {
    return v1.dx * v2.dy - v1.dy * v2.dx;
}

// Function to calculate the area of a triangle defined by three points
double triangle_area(Point p1, Point p2, Point p3) {
    Vector v1 = {p2.x - p1.x, p2.y - p1.y};
    Vector v2 = {p3.x - p1.x, p3.y - p1.y};
    return 0.5 * fabs(cross_product(v1, v2));
}

// Function to check if a point lies inside a convex polygon
bool is_inside_convex_polygon(Point p, Point polygon[], int num_vertices) {
    // Calculate the sum of the signed areas of the triangles formed by the point and each pair of consecutive vertices in the polygon
    double total_area = 0;
    for (int i = 0; i < num_vertices; i++) {
        int j = (i + 1) % num_vertices;
        total_area += triangle_area(p, polygon[i], polygon[j]);
    }
    
    // If the total area is non-zero, then the point is inside the polygon
    return total_area != 0;
}

// Function to test the above functions
int main() {
    // Define a set of test points and a convex polygon
    Point test_points[] = {{1, 2}, {3, 4}, {5, 6}};
    Point polygon[] = {{0, 0}, {3, 0}, {3, 3}, {0, 3}};
    int num_vertices = 4;

    // Calculate the distance between the first two test points
    double distance_test = distance(test_points[0], test_points[1]);
    printf("Distance between (1, 2) and (3, 4): %.2f\n", distance_test);

    // Calculate the dot product of the first two test points
    Vector v1 = {test_points[0].x, test_points[0].y};
    Vector v2 = {test_points[1].x, test_points[1].y};
    double dot_product_test = dot_product(v1, v2);
    printf("Dot product of (1, 2) and (3, 4): %.2f\n", dot_product_test);

    // Calculate the cross product of the first two test points
    double cross_product_test = cross_product(v1, v2);
    printf("Cross product of (1, 2) and (3, 4): %.2f\n", cross_product_test);

    // Calculate the area of the triangle defined by the test points
    double triangle_area_test = triangle_area(test_points[0], test_points[1], test_points[2]);
    printf("Area of the triangle defined by (1, 2), (3, 4), and (5, 6): %.2f\n", triangle_area_test);
    
    // Check if each test point is inside the convex polygon
    for (int i = 0; i < 3; i++) {
        bool inside_polygon = is_inside_convex_polygon(test_points[i], polygon, num_vertices);
        printf("Is point (%d, %d) inside the polygon? %s\n", test_points[i].x, test_points[i].y, inside_polygon ? "Yes" : "No");
    }

    return 0;
}