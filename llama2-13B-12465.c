//LLAMA2-13B DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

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

void drawCircle(struct Circle *circle) {
    int x = circle->center.x;
    int y = circle->center.y;
    int radius = circle->radius;

    for (int i = 0; i < 100; i++) {
        printf("(%.2f,%.2f) ", x + (rand() % 20 - 10) * radius / 10, y + (rand() % 20 - 10) * radius / 10);
    }
}

void drawLine(struct Line *line) {
    int x1 = line->start.x;
    int y1 = line->start.y;
    int x2 = line->end.x;
    int y2 = line->end.y;

    for (int i = 0; i < 100; i++) {
        printf("(%.2f,%.2f) ", x1 + (rand() % 20 - 10) * (x2 - x1) / 10, y1 + (rand() % 20 - 10) * (y2 - y1) / 10);
    }
}

int main() {
    struct Circle circle;
    circle.center.x = 100;
    circle.center.y = 100;
    circle.radius = 50;

    struct Line line;
    line.start.x = 200;
    line.start.y = 200;
    line.end.x = 300;
    line.end.y = 300;

    drawCircle(&circle);
    drawLine(&line);

    return 0;
}