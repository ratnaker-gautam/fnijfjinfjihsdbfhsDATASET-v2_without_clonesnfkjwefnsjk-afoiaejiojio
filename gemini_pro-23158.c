//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

Circle *create_circle(Point center, double radius) {
    Circle *circle = malloc(sizeof(Circle));
    if (circle == NULL) {
        return NULL;
    }
    circle->center = center;
    circle->radius = radius;
    return circle;
}

void free_circle(Circle *circle) {
    free(circle);
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

int is_inside_circle(Circle *circle, Point point) {
    double distance_to_center = distance(circle->center, point);
    return distance_to_center <= circle->radius;
}

int main() {
    Point center = {0.0, 0.0};
    double radius = 5.0;
    Circle *circle = create_circle(center, radius);
    if (circle == NULL) {
        return EXIT_FAILURE;
    }

    Point point;
    while (1) {
        printf("Enter a point (x, y): ");
        scanf("%lf %lf", &point.x, &point.y);
        if (is_inside_circle(circle, point)) {
            printf("The point is inside the circle.\n");
        } else {
            printf("The point is outside the circle.\n");
        }
    }

    free_circle(circle);
    return EXIT_SUCCESS;
}