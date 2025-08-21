//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    float x, y, z;
    float w;
} point4d;

void print_point4d(point4d p) {
    printf("(%.2f, %.2f, %.2f, %.2f)", p.x, p.y, p.z, p.w);
}

point4d add_point4d(point4d p1, point4d p2) {
    point4d result;

    result.x = p1.x + p2.x;
    result.y = p1.y + p2.y;
    result.z = p1.z + p2.z;
    result.w = p1.w + p2.w;

    return result;
}

point4d sub_point4d(point4d p1, point4d p2) {
    point4d result;

    result.x = p1.x - p2.x;
    result.y = p1.y - p2.y;
    result.z = p1.z - p2.z;
    result.w = p1.w - p2.w;

    return result;
}

int main() {
    point4d p1 = {1.0, 2.0, 3.0, 4.0};
    point4d p2 = {2.0, 3.0, 4.0, 5.0};
    point4d sum, diff;

    sum = add_point4d(p1, p2);
    diff = sub_point4d(p1, p2);

    printf("Point P1: ");
    print_point4d(p1);

    printf("\nPoint P2: ");
    print_point4d(p2);

    printf("\nSum of P1 and P2: ");
    print_point4d(sum);

    printf("\nDifference of P1 and P2: ");
    print_point4d(diff);

    return 0;
}