//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { double x, y; } point_t;

void print_point(point_t p) {
    printf("(%lf, %lf)", p.x, p.y);
}

point_t subtract_point(point_t a, point_t b) {
    point_t result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
}

double dot_product(point_t a, point_t b) {
    return a.x * b.x + a.y * b.y;
}

point_t scale_point(point_t v, double s) {
    point_t result;
    result.x = v.x * s;
    result.y = v.y * s;
    return result;
}

point_t line_intersection(point_t p1, point_t p2, point_t p3, point_t p4) {
    point_t direction1, direction2, difference, result;

    direction1 = subtract_point(p2, p1);
    direction2 = subtract_point(p4, p3);

    double determinant = dot_product(direction1, direction2);

    if (determinant == 0.0) {
        printf("Error: lines do not intersect\n");
        exit(EXIT_FAILURE);
    }

    difference = subtract_point(p1, p3);
    result = scale_point(difference, dot_product(difference, direction2) / determinant);

    return result;
}

int main(void) {
    point_t p1 = { 1.0, 2.0 };
    point_t p2 = { 3.0, 4.0 };
    point_t p3 = { 5.0, 6.0 };
    point_t p4 = { 7.0, 8.0 };

    point_t intersection;

    intersection = line_intersection(p1, p2, p3, p4);

    printf("Intersection point: ");
    print_point(intersection);

    return EXIT_SUCCESS;
}