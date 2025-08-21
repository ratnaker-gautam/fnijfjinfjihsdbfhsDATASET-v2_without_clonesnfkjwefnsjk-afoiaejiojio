//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 10
#define M 5

typedef struct {
    int x;
    int y;
} point_t;

typedef struct {
    point_t p1;
    point_t p2;
} line_t;

typedef struct {
    line_t l1;
    line_t l2;
} polygon_t;

point_t random_point(void) {
    return (point_t) {
        (int) (rand() % N) - N / 2,
        (int) (rand() % N) - N / 2
    };
}

line_t random_line(void) {
    point_t p1 = random_point();
    point_t p2 = random_point();
    return (line_t) {
        .p1 = p1,
        .p2 = p2
    };
}

polygon_t random_polygon(int n) {
    polygon_t poly = (polygon_t) {
        .l1 = random_line(),
        .l2 = random_line()
    };
    for (int i = 2; i < n; i++) {
        poly.l1 = (line_t) {
            .p1 = random_point(),
            .p2 = random_point()
        };
        poly.l2 = (line_t) {
            .p1 = random_point(),
            .p2 = random_point()
        };
    }
    return poly;
}

int main() {
    srand(time(NULL));
    polygon_t poly = random_polygon(M);
    printf("Random polygon with %d sides\n", M);
    for (int i = 0; i < M; i++) {
        printf("Segment %d: %d-%d\n", i + 1, poly.l1.p1.x, poly.l1.p1.y);
        printf("Segment %d: %d-%d\n", i + 1, poly.l2.p2.x, poly.l2.p2.y);
    }
    return 0;
}