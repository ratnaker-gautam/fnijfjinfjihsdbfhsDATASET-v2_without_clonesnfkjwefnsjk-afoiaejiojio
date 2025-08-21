//LLAMA2-13B DATASET v1.0 Category: Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point p1;
    Point p2;
} Line;

typedef struct {
    Line l1;
    Line l2;
} Shape;

void draw_point(int x, int y) {
    printf("(%d, %d)", x, y);
}

void draw_line(Point p1, Point p2) {
    printf("Line(%d, %d) -> (%d, %d)\n", p1.x, p1.y, p2.x, p2.y);
}

void draw_shape(Shape s) {
    printf("Shape:\n");
    draw_line(s.l1.p1, s.l1.p2);
    draw_line(s.l2.p1, s.l2.p2);
}

int main() {
    srand(time(NULL));

    // Create a random shape
    Shape s;
    s.l1.p1.x = rand() % WINDOW_WIDTH;
    s.l1.p1.y = rand() % WINDOW_HEIGHT;
    s.l1.p2.x = rand() % WINDOW_WIDTH;
    s.l1.p2.y = rand() % WINDOW_HEIGHT;
    s.l2.p1.x = rand() % WINDOW_WIDTH;
    s.l2.p1.y = rand() % WINDOW_HEIGHT;
    s.l2.p2.x = rand() % WINDOW_WIDTH;
    s.l2.p2.y = rand() % WINDOW_HEIGHT;

    // Draw the shape
    draw_shape(s);

    return 0;
}