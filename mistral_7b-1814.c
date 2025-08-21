//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: realistic
#include <stdio.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    double x, y;
} Point;

void print_point(Point p) {
    printf("(%lf, %lf)", p.x, p.y);
}

Point add_points(Point p1, Point p2) {
    Point result;
    result.x = p1.x + p2.x;
    result.y = p1.y + p2.y;
    return result;
}

Point sub_points(Point p1, Point p2) {
    Point result;
    result.x = p1.x - p2.x;
    result.y = p1.y - p2.y;
    return result;
}

Point multiply_points_by_scalar(Point p, double scalar) {
    Point result;
    result.x = p.x * scalar;
    result.y = p.y * scalar;
    return result;
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    Point p1 = {3.0, 4.0};
    Point p2 = {1.0, 2.0};
    double scalar = 2.0;
    Point sum, sub, mult;

    print_point(p1);
    printf(" + ");
    print_point(p2);
    printf(" = ");
    sum = add_points(p1, p2);
    print_point(sum);
    printf("\n");

    print_point(p1);
    printf(" - ");
    print_point(p2);
    printf(" = ");
    sub = sub_points(p1, p2);
    print_point(sub);
    printf("\n");

    print_point(p1);
    printf(" * 2 = ");
    mult = multiply_points_by_scalar(p1, scalar);
    print_point(mult);
    printf("\n");

    printf("Distance between points: %.2lf\n", distance(p1, p2));

    return 0;
}