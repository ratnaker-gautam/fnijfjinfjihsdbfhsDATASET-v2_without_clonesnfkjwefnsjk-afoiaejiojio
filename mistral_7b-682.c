//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define line structure
typedef struct {
    double a, b, c, x, y;
} Line;

// Function to calculate line determinant
double determinant(Line l1, Line l2) {
    return l1.a * l2.b - l1.b * l2.a;
}

// Function to find intersection point of two lines
void find_intersection(Line l1, Line l2, Line* result) {
    double determinant_val = determinant(l1, l2);

    if (determinant_val == 0.0) { // Lines are parallel
        printf("Error: Lines do not intersect!\n");
        exit(EXIT_FAILURE);
    }

    result->x = (l2.b * l1.c - l1.b * l2.c) / determinant_val;
    result->y = (l1.a * l2.c - l2.a * l1.c) / determinant_val;
}

int main(void) {
    Line line1, line2, intersection;

    printf("Line 1 setup:\n");
    printf("Enter coefficients a, b, and c: ");
    scanf("%lf %lf %lf", &line1.a, &line1.b, &line1.c);

    printf("Enter point (x, y) on line 1: ");
    scanf("%lf %lf", &line1.x, &line1.y);

    printf("Line 2 setup:\n");
    printf("Enter coefficients a, b, and c: ");
    scanf("%lf %lf %lf", &line2.a, &line2.b, &line2.c);

    printf("Enter point (x, y) on line 2: ");
    scanf("%lf %lf", &line2.x, &line2.y);

    // Calculate intersection point
    find_intersection(line1, line2, &intersection);

    printf("Intersection point: (%.2f, %.2f)\n", intersection.x, intersection.y);

    return EXIT_SUCCESS;
}