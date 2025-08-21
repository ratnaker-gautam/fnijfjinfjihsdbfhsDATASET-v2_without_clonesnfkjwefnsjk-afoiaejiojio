//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    float x, y;
} Point;

typedef struct {
    Point center;
    float radius;
} Circle;

void init_random_seed() {
    srand(time(NULL));
}

Point random_point() {
    Point p;
    p.x = rand() % 1000;
    p.y = rand() % 1000;
    return p;
}

Circle random_circle() {
    Circle c;
    c.center.x = rand() % 1000;
    c.center.y = rand() % 1000;
    c.radius = rand() % 500 + 50;
    return c;
}

int is_point_in_circle(Point p, Circle c) {
    float dist = sqrt(pow(p.x - c.center.x, 2) + pow(p.y - c.center.y, 2));
    return dist <= c.radius;
}

int main() {
    init_random_seed();

    Circle c = random_circle();
    Point p = random_point();

    if (is_point_in_circle(p, c)) {
        printf("The point (%f, %f) is inside the circle with center (%f, %f) and radius %f\n", p.x, p.y, c.center.x, c.center.y, c.radius);
    } else {
        printf("The point (%f, %f) is outside the circle with center (%f, %f) and radius %f\n", p.x, p.y, c.center.x, c.center.y, c.radius);
    }

    return 0;
}