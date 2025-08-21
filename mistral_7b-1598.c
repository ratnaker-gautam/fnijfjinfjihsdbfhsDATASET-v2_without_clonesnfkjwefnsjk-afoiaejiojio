//MISTRAL-7B DATASET v1.0 Category: Game ; Style: mathematical
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

void calculate_distance(Point p1, Point p2, double *distance) {
    double dx, dy, dist;

    dx = p2.x - p1.x;
    dy = p2.y - p1.y;
    dist = sqrt(dx * dx + dy * dy);
    *distance = dist;
}

int main() {
    Point p1 = {0.0, 0.0};
    Point p2 = {3.0, 4.0};
    double distance;

    calculate_distance(p1, p2, &distance);

    printf("The distance between points (%lf, %lf) and (%lf, %lf) is %lf.\n",
           p1.x, p1.y, p2.x, p2.y, distance);

    double a = 2.0, b = 3.0, c = 1.0;
    double discriminant = b * b - 4.0 * a * c;

    if (discriminant > 0) {
        double x1, x2;
        x1 = (-b + sqrt(discriminant)) / (2 * a);
        x2 = (-b - sqrt(discriminant)) / (2 * a);

        printf("The roots of the quadratic equation ax^2 + bx + c = 0 are x1 = %lf and x2 = %lf.\n", x1, x2);
    } else if (discriminant == 0) {
        double x = -b / (2 * a);

        printf("The root of the quadratic equation ax^2 + bx + c = 0 is x = %lf.\n", x);
    } else {
        double real_part = -b / (2 * a);
        double imaginary_part = sqrt(-discriminant) / (2 * a);

        printf("The roots of the quadratic equation ax^2 + bx + c = 0 are %lf + %lfi and %lf - %lfi.\n",
               real_part, imaginary_part, real_part, imaginary_part);
    }

    double factorial = 1.0;
    int n = 5;

    for (int i = 1; i <= n; i++) {
        factorial *= i;
    }

    printf("The factorial of %d is %lf.\n", n, factorial);

    return 0;
}