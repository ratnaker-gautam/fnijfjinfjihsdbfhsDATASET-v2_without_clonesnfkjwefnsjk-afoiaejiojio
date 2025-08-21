//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define MAX_ITERATIONS 1000000
#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

void generate_points(int num_points, Point* points) {
    for (int i = 0; i < num_points; i++) {
        points[i].x = rand() % 1000;
        points[i].y = rand() % 1000;
    }
}

void mandelbrot_set(int num_points, Point* points) {
    for (int i = 0; i < num_points; i++) {
        double real = points[i].x;
        double imag = points[i].y;
        double x = 0;
        double y = 0;
        int iterations = 0;
        while (iterations < MAX_ITERATIONS && pow(x*x + y*y, 2) < 4) {
            double temp_x = x*x - y*y + real;
            double temp_y = 2*x*y + imag;
            x = temp_x;
            y = temp_y;
            iterations++;
        }
        if (iterations == MAX_ITERATIONS) {
            points[i].x = -1;
        } else {
            points[i].x = iterations;
        }
    }
}

void print_mandelbrot_set(int num_points, Point* points) {
    for (int i = 0; i < num_points; i++) {
        printf("%d ", points[i].x);
    }
}

int main() {
    int num_points = 1000000;
    Point* points = malloc(num_points * sizeof(Point));
    if (points == NULL) {
        printf("Error: could not allocate memory!\n");
        exit(1);
    }
    generate_points(num_points, points);
    mandelbrot_set(num_points, points);
    print_mandelbrot_set(num_points, points);
    free(points);
    return 0;
}