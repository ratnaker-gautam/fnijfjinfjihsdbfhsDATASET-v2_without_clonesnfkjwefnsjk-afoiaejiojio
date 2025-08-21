//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 10

struct Point {
    int x;
    int y;
};

struct Line {
    struct Point start;
    struct Point end;
};

struct Circle {
    int center_x;
    int center_y;
    int radius;
};

void draw_circle(struct Circle circle) {
    int x = circle.center_x;
    int y = circle.center_y;
    int radius = circle.radius;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (((x + i) % N) == 0 && ((y + j) % N) == 0) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_line(struct Line line) {
    struct Point start = line.start;
    struct Point end = line.end;

    for (int i = 0; i < N; i++) {
        printf("%d", start.x + i);
        printf(" ");
        printf("%d", start.y + i);
        printf("\n");
        start.x += i;
        start.y += i;
    }
}

void draw_point(struct Point point) {
    printf("%d", point.x);
    printf(" ");
    printf("%d", point.y);
    printf("\n");
}

void main() {
    struct Circle circle;
    circle.center_x = 10;
    circle.center_y = 20;
    circle.radius = 5;

    struct Line line;
    line.start.x = 30;
    line.start.y = 40;
    line.end.x = 60;
    line.end.y = 80;

    struct Point point;
    point.x = 20;
    point.y = 30;

    draw_circle(circle);
    draw_line(line);
    draw_point(point);
}