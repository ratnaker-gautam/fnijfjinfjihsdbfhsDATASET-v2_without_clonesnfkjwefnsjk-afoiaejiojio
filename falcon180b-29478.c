//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

void init(int *seed) {
    srand(*seed);
}

Point random_point(Circle c) {
    Point p;
    p.x = rand() % (c.center.x * 2) - c.center.x;
    p.y = rand() % (c.center.y * 2) - c.center.y;
    return p;
}

int main(int argc, char *argv[]) {
    int seed = (int)time(NULL);
    init(&seed);

    Circle circle;
    circle.center.x = rand() % 10;
    circle.center.y = rand() % 10;
    circle.radius = rand() % 10;

    Point p1 = random_point(circle);
    Point p2 = random_point(circle);

    double dist1 = sqrt(pow(p1.x - circle.center.x, 2) + pow(p1.y - circle.center.y, 2));
    double dist2 = sqrt(pow(p2.x - circle.center.x, 2) + pow(p2.y - circle.center.y, 2));

    if (dist1 < circle.radius && dist2 < circle.radius) {
        printf("Both points are inside the circle\n");
    } else if (dist1 < circle.radius) {
        printf("Only point 1 is inside the circle\n");
    } else if (dist2 < circle.radius) {
        printf("Only point 2 is inside the circle\n");
    } else {
        printf("Neither point is inside the circle\n");
    }

    return 0;
}