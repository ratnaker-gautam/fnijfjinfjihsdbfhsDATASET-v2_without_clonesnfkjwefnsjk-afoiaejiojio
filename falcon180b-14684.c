//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Point;

void print_point(Point p) {
    printf("(%d, %d)\n", p.x, p.y);
}

Point add_points(Point p1, Point p2) {
    Point result = {p1.x + p2.x, p1.y + p2.y};
    return result;
}

Point subtract_points(Point p1, Point p2) {
    Point result = {p1.x - p2.x, p1.y - p2.y};
    return result;
}

int distance_squared(Point p1, Point p2) {
    int dx = p1.x - p2.x;
    int dy = p1.y - p2.y;
    return dx * dx + dy * dy;
}

int main() {
    Point p1 = {3, 4};
    Point p2 = {1, 2};
    Point p3 = {5, 6};

    printf("p1: ");
    print_point(p1);

    printf("p2: ");
    print_point(p2);

    printf("p3: ");
    print_point(p3);

    Point sum = add_points(p1, p2);
    printf("sum: ");
    print_point(sum);

    Point diff = subtract_points(p1, p2);
    printf("diff: ");
    print_point(diff);

    int dist_squared = distance_squared(p1, p2);
    printf("distance squared: %d\n", dist_squared);

    return 0;
}