//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

Point calculate_circle_centre(Point p1, Point p2, Point p3);
double distance(Point p1, Point p2);

int main(int argc, char const *argv[])
{
    Point p1 = {1.0, 1.0}, p2 = {4.0, 4.0}, p3 = {7.0, 7.0};
    Point centre;

    centre = calculate_circle_centre(p1, p2, p3);
    printf("The centre of the circle is at (%.2f, %.2f)\n", centre.x, centre.y);

    return 0;
}

Point calculate_circle_centre(Point p1, Point p2, Point p3)
{
    double a, b, discriminant, x, y;

    a = pow(pow(p2.x - p1.x, 2.0) + pow(p2.y - p1.y, 2.0), 1.5);
    b = 4 * (pow(p1.x - p3.x, 2.0) + pow(p1.y - p3.y, 2.0) +
                 pow(p2.x - p3.x, 2.0) + pow(p2.y - p3.y, 2.0) -
            2 * (pow(p1.x - p3.x, 2.0) + pow(p1.y - p3.y, 2.0) +
                 pow(p2.x - p1.x, 2.0) + pow(p2.y - p1.y, 2.0)));

    discriminant = pow(b, 2.0) - 4 * pow(a, 3.0);

    if (discriminant < 0) {
        fprintf(stderr, "Error: Points do not form a circle\n");
        exit(EXIT_FAILURE);
    }

    x = (-b / (2 * a));
    y = sqrt(pow(a, 2.0) / (4 * a) + pow(x, 2.0));

    return (Point){x, y};
}

double distance(Point p1, Point p2)
{
    return sqrt(pow(p1.x - p2.x, 2.0) + pow(p1.y - p2.y, 2.0));
}