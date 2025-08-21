//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: peaceful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

// Define a structure to represent a point in 2D space
typedef struct point {
    double x;
    double y;
} point;

// Define a structure to represent a rectangle
typedef struct rectangle {
    point bottom_left;
    point top_right;
} rectangle;

// Create a new point with the given coordinates
point make_point(double x, double y) {
    point p;
    p.x = x;
    p.y = y;
    return p;
}

// Create a new rectangle with the given bottom left and top right points
rectangle make_rectangle(point bottom_left, point top_right) {
    rectangle r;
    r.bottom_left = bottom_left;
    r.top_right = top_right;
    return r;
}

// Check if a point is inside a rectangle
int is_point_inside_rectangle(point p, rectangle r) {
    return (p.x >= r.bottom_left.x && p.x <= r.top_right.x && p.y >= r.bottom_left.y && p.y <= r.top_right.y);
}

// Check if two rectangles intersect
int do_rectangles_intersect(rectangle r1, rectangle r2) {
    return (r1.bottom_left.x <= r2.top_right.x && r1.top_right.x >= r2.bottom_left.x && r1.bottom_left.y <= r2.top_right.y && r1.top_right.y >= r2.bottom_left.y);
}

// Find the center of a rectangle
point find_center_of_rectangle(rectangle r) {
    point center;
    center.x = (r.bottom_left.x + r.top_right.x) / 2;
    center.y = (r.bottom_left.y + r.top_right.y) / 2;
    return center;
}

// Find the area of a rectangle
double find_area_of_rectangle(rectangle r) {
    return (r.top_right.x - r.bottom_left.x) * (r.top_right.y - r.bottom_left.y);
}

// Find the perimeter of a rectangle
double find_perimeter_of_rectangle(rectangle r) {
    return 2 * (r.top_right.x - r.bottom_left.x + r.top_right.y - r.bottom_left.y);
}

// Print the details of a rectangle
void print_rectangle(rectangle r) {
    printf("Bottom left: (%f, %f)\n", r.bottom_left.x, r.bottom_left.y);
    printf("Top right: (%f, %f)\n", r.top_right.x, r.top_right.y);
    printf("Center: (%f, %f)\n", find_center_of_rectangle(r).x, find_center_of_rectangle(r).y);
    printf("Area: %f\n", find_area_of_rectangle(r));
    printf("Perimeter: %f\n", find_perimeter_of_rectangle(r));
}

int main() {
    // Create two rectangles
    rectangle r1 = make_rectangle(make_point(0, 0), make_point(10, 10));
    rectangle r2 = make_rectangle(make_point(5, 5), make_point(15, 15));

    // Print the details of the rectangles
    printf("Rectangle 1:\n");
    print_rectangle(r1);
    printf("\n");
    printf("Rectangle 2:\n");
    print_rectangle(r2);
    printf("\n");

    // Check if the rectangles intersect
    if (do_rectangles_intersect(r1, r2)) {
        printf("The rectangles intersect.\n");
    } else {
        printf("The rectangles do not intersect.\n");
    }

    return 0;
}