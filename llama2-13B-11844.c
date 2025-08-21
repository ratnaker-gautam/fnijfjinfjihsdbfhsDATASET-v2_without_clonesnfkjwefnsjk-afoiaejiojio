//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <inttypes.h>

#define N 1000000
#define M 10000
#define K 10

struct point {
    int x;
    int y;
};

struct line {
    struct point start;
    struct point end;
};

struct rectangle {
    struct point top_left;
    struct point bottom_right;
};

void init_data(struct rectangle *rectangles, int num_rectangles) {
    int i;
    for (i = 0; i < num_rectangles; i++) {
        rectangles[i].top_left.x = (i % 2) ? 100 : -100;
        rectangles[i].top_left.y = (i % 3) ? 100 : -100;
        rectangles[i].bottom_right.x = rectangles[i].top_left.x + 100;
        rectangles[i].bottom_right.y = rectangles[i].top_left.y + 100;
    }
}

void draw_rectangles(struct rectangle *rectangles, int num_rectangles) {
    int i;
    for (i = 0; i < num_rectangles; i++) {
        printf("Rectangle %d: (%d, %d) - (%d, %d)\n", i, rectangles[i].top_left.x, rectangles[i].top_left.y, rectangles[i].bottom_right.x, rectangles[i].bottom_right.y);
    }
}

void calculate_intersections(struct line *lines, int num_lines, struct rectangle *rectangles, int num_rectangles) {
    int i, j;
    for (i = 0; i < num_lines; i++) {
        for (j = 0; j < num_rectangles; j++) {
            struct point p1 = lines[i].start;
            struct point p2 = lines[i].end;
            struct point q1 = rectangles[j].top_left;
            struct point q2 = rectangles[j].bottom_right;
            if (check_intersection(p1, p2, q1, q2)) {
                printf("Line %d intersects with Rectangle %d at (%d, %d)\n", i, j, p1.x, p1.y);
            }
        }
    }
}

int check_intersection(struct point p1, struct point p2, struct point q1, struct point q2) {
    return (p1.x > q1.x && p1.x < q2.x && p2.x > q1.x && p2.x < q2.x) ||
           (p1.y > q1.y && p1.y < q2.y && p2.y > q1.y && p2.y < q2.y);
}

int main() {
    struct rectangle rectangles[N];
    struct line lines[M];
    int num_rectangles = N / K;
    int num_lines = M / K;

    init_data(rectangles, num_rectangles);
    draw_rectangles(rectangles, num_rectangles);

    calculate_intersections(lines, num_lines, rectangles, num_rectangles);

    return 0;
}