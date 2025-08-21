//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define _USE_MATH_DEFINES

// Data structures for storing points and circles
typedef struct Point {
    double x;
    double y;
} Point;

typedef struct Circle {
    Point center;
    double radius;
} Circle;

// Function prototypes
Point get_random_point(double min_x, double max_x, double min_y, double max_y);
Circle get_random_circle(double min_x, double max_x, double min_y, double max_y, double min_radius, double max_radius);
int do_circles_intersect(const Circle* circle1, const Circle* circle2);
int is_point_inside_circle(const Circle* circle, const Point* point);
void print_circle(const Circle* circle);

int main() {
    // Let's generate some random circles and points to play with!
    srand(time(NULL));

    // Define the boundaries for our circles and points
    double min_x = -100.0;
    double max_x = 100.0;
    double min_y = -100.0;
    double max_y = 100.0;

    // Create an array of 10 random circles
    Circle circles[10];
    for (int i = 0; i < 10; i++) {
        circles[i] = get_random_circle(min_x, max_x, min_y, max_y, 10.0, 50.0);
    }

    // Create an array of 10 random points
    Point points[10];
    for (int i = 0; i < 10; i++) {
        points[i] = get_random_point(min_x, max_x, min_y, max_y);
    }

    // Now let's have some fun!

    // Print out the circles and points
    printf("Circles:\n");
    for (int i = 0; i < 10; i++) {
        print_circle(&circles[i]);
    }
    printf("\n");

    printf("Points:\n");
    for (int i = 0; i < 10; i++) {
        printf("(%f, %f)\n", points[i].x, points[i].y);
    }
    printf("\n");

    // Check if any of the circles intersect
    int num_intersecting_circles = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            if (do_circles_intersect(&circles[i], &circles[j])) {
                printf("Circles %d and %d intersect!\n", i, j);
                num_intersecting_circles++;
            }
        }
    }

    if (num_intersecting_circles == 0) {
        printf("No circles intersect.\n");
    }
    printf("\n");

    // Check if any of the points are inside any of the circles
    int num_points_inside_circles = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (is_point_inside_circle(&circles[i], &points[j])) {
                printf("Point %d is inside circle %d!\n", j, i);
                num_points_inside_circles++;
            }
        }
    }

    if (num_points_inside_circles == 0) {
        printf("No points are inside any circles.\n");
    }

    return 0;
}

// Function to generate a random point within a given range
Point get_random_point(double min_x, double max_x, double min_y, double max_y) {
    Point point;

    point.x = min_x + (max_x - min_x) * (double)rand() / (double)RAND_MAX;
    point.y = min_y + (max_y - min_y) * (double)rand() / (double)RAND_MAX;

    return point;
}

// Function to generate a random circle within a given range
Circle get_random_circle(double min_x, double max_x, double min_y, double max_y, double min_radius, double max_radius) {
    Circle circle;

    circle.center = get_random_point(min_x, max_x, min_y, max_y);
    circle.radius = min_radius + (max_radius - min_radius) * (double)rand() / (double)RAND_MAX;

    return circle;
}

// Function to check if two circles intersect
int do_circles_intersect(const Circle* circle1, const Circle* circle2) {
    double dx = circle1->center.x - circle2->center.x;
    double dy = circle1->center.y - circle2->center.y;
    double distance_between_centers = sqrt(dx * dx + dy * dy);

    return distance_between_centers <= (circle1->radius + circle2->radius);
}

// Function to check if a point is inside a circle
int is_point_inside_circle(const Circle* circle, const Point* point) {
    double dx = circle->center.x - point->x;
    double dy = circle->center.y - point->y;
    double distance_from_center = sqrt(dx * dx + dy * dy);

    return distance_from_center <= circle->radius;
}

// Function to print a circle
void print_circle(const Circle* circle) {
    printf("Center: (%f, %f)\n", circle->center.x, circle->center.y);
    printf("Radius: %f\n", circle->radius);
}