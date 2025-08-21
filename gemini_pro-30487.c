//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

typedef struct {
    double x, y;
} point;

point polar(double r, double theta) {
    return (point){r * cos(theta), r * sin(theta)};
}

point rotate(point p, double theta) {
    return (point){p.x * cos(theta) - p.y * sin(theta),
                     p.x * sin(theta) + p.y * cos(theta)};
}

point scale(point p, double factor) {
    return (point){p.x * factor, p.y * factor};
}

point translate(point p, point t) {
    return (point){p.x + t.x, p.y + t.y};
}

double distance(point p1, point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void draw_spiral(int n, double r_min, double r_max, double theta_min, double theta_max) {
    int i;
    double theta_step = (theta_max - theta_min) / n;
    double r_step = (r_max - r_min) / n;
    point p;
    for (i = 0; i < n; i++) {
        p = polar(r_min + i * r_step, theta_min + i * theta_step);
        printf("%f %f\n", p.x, p.y);
    }
}

void draw_fermat_spiral(int n, double r_min, double r_max, double theta_min, double theta_max) {
    int i;
    double theta_step = (theta_max - theta_min) / n;
    double r_step = (r_max - r_min) / n;
    point p;
    for (i = 0; i < n; i++) {
        p = polar(r_min + i * r_step, theta_min + i * theta_step * i);
        printf("%f %f\n", p.x, p.y);
    }
}

void draw_golden_spiral(int n, double r_min, double r_max, double theta_min, double theta_max) {
    int i;
    double theta_step = (theta_max - theta_min) / n;
    double r_step = (r_max - r_min) / n;
    point p;
    for (i = 0; i < n; i++) {
        p = polar(r_min + i * r_step, theta_min + i * theta_step * pow(E, i));
        printf("%f %f\n", p.x, p.y);
    }
}

int main() {
    int n = 1000;
    double r_min = 0.0;
    double r_max = 10.0;
    double theta_min = 0.0;
    double theta_max = 2 * PI;

    draw_spiral(n, r_min, r_max, theta_min, theta_max);
    draw_fermat_spiral(n, r_min, r_max, theta_min, theta_max);
    draw_golden_spiral(n, r_min, r_max, theta_min, theta_max);

    return 0;
}