//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RADIUS 1.0
#define CENTER 0.0
#define BOUND 10.0

typedef struct {
    double x, y;
} Vector;

typedef struct {
    double x, y;
} Point;

void random_vector(Vector *v) {
    v->x = (double)rand() / RAND_MAX;
    v->y = (double)rand() / RAND_MAX;
}

void random_point(Point *p) {
    p->x = (double)rand() / RAND_MAX;
    p->y = (double)rand() / RAND_MAX;
}

double distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    srand(time(NULL));
    Vector v1, v2;
    Point p1, p2;
    double angle = 0.0;
    int i;

    for (i = 0; i < 1000; i++) {
        random_vector(&v1);
        random_vector(&v2);
        random_point(&p1);
        random_point(&p2);

        angle += acos(cos(angle) * cos(angle) + sin(angle) * sin(angle));
        angle = fmod(angle, 2.0 * PI);

        printf("%d %lf\n", i, angle);
    }

    return 0;
}