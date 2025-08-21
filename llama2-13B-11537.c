//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRLEN 1024
#define MAX_POINTS 1000

struct Point {
    int x;
    int y;
};

struct Line {
    struct Point start;
    struct Point end;
};

struct Circle {
    struct Point center;
    int radius;
};

void generate_random_points(struct Point *points, int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        points[i].x = rand() % 1000 - 500;
        points[i].y = rand() % 1000 - 500;
    }
}

void draw_line(struct Line line, int color) {
    printf("Drawing line from (%d, %d) to (%d, %d) in color %d...\n", line.start.x, line.start.y, line.end.x, line.end.y, color);
    for (int i = 0; i < 10; i++) {
        printf("*");
    }
    printf("\n");
}

void draw_circle(struct Circle circle, int color) {
    printf("Drawing circle at (%d, %d) with radius %d in color %d...\n", circle.center.x, circle.center.y, circle.radius, color);
    for (int i = 0; i < 10; i++) {
        printf("*");
    }
    printf("\n");
}

int main() {
    struct Point points[MAX_POINTS];
    struct Line lines[MAX_POINTS];
    struct Circle circles[MAX_POINTS];
    int i, j, k;

    generate_random_points(points, MAX_POINTS);

    for (i = 0; i < MAX_POINTS; i++) {
        lines[i].start = points[i];
        lines[i].end = points[i];
        draw_line(lines[i], i % 2 == 0 ? 1 : 2);
    }

    for (j = 0; j < MAX_POINTS; j++) {
        circles[j].center = points[j];
        circles[j].radius = 5;
        draw_circle(circles[j], j % 2 == 0 ? 3 : 4);
    }

    return 0;
}