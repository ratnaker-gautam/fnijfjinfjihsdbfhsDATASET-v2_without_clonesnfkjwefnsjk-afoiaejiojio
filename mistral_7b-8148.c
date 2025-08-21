//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define RAD_TO_DEG 57.29577951308232

typedef struct {
    double x, y;
} Point;

typedef struct {
    double magnitude, x, y;
} Vector;

void rand_vec(Vector *vec) {
    vec->x = (rand() / (RAND_MAX + 1.0)) * 2 - 1;
    vec->y = (rand() / (RAND_MAX + 1.0)) * 2 - 1;
    vec->magnitude = sqrt(vec->x * vec->x + vec->y * vec->y);
}

Point create_point(double x, double y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Vector create_vector(double x, double y) {
    Vector v;
    v.x = x;
    v.y = y;
    v.magnitude = sqrt(x * x + y * y);
    return v;
}

Vector add_vectors(Vector a, Vector b) {
    Vector result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.magnitude = sqrt(result.x * result.x + result.y * result.y);
    return result;
}

double dot_product(Vector a, Vector b) {
    return a.x * b.x + a.y * b.y;
}

void print_vector(Vector vec) {
    printf("(%lf, %lf) | | (%lf)\n", vec.x, vec.y, vec.magnitude);
}

int main() {
    srand(time(NULL));

    Vector v1, v2, sum;

    printf("Generating 2 random vectors...\n");

    rand_vec(&v1);
    rand_vec(&v2);

    printf("Vector 1: ");
    print_vector(v1);

    printf("Vector 2: ");
    print_vector(v2);

    printf("Adding vectors...\n");

    sum = add_vectors(v1, v2);

    printf("Sum: ");
    print_vector(sum);

    double dot_result = dot_product(v1, v2);
    double sum_magnitude = sum.magnitude;

    printf("Dot product: %lf\n", dot_result);
    printf("Sum magnitude: %lf\n", sum_magnitude);

    double angle = acos(dot_result / (v1.magnitude * v2.magnitude)) * RAD_TO_DEG;
    printf("Angle between vectors: %lf degrees\n", angle);

    return 0;
}