//LLAMA2-13B DATASET v1.0 Category: Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point p1, p2;
} Line;

typedef struct {
    Line l1, l2;
} Shape;

Shape create_shape(void) {
    Shape s;
    s.l1.p1.x = rand() % WINDOW_WIDTH;
    s.l1.p1.y = rand() % WINDOW_HEIGHT;
    s.l1.p2.x = rand() % WINDOW_WIDTH;
    s.l1.p2.y = rand() % WINDOW_HEIGHT;

    s.l2.p1.x = rand() % WINDOW_WIDTH;
    s.l2.p1.y = rand() % WINDOW_HEIGHT;
    s.l2.p2.x = rand() % WINDOW_WIDTH;
    s.l2.p2.y = rand() % WINDOW_HEIGHT;

    return s;
}

void draw_shape(Shape s, int x, int y) {
    draw_line(s.l1.p1.x, s.l1.p1.y, s.l1.p2.x, s.l1.p2.y, x, y);
    draw_line(s.l2.p1.x, s.l2.p1.y, s.l2.p2.x, s.l2.p2.y, x, y);
}

void draw_line(int x1, int y1, int x2, int y2, int x, int y) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int x3 = x + dx / 2;
    int y3 = y + dy / 2;
    draw_point(x3, y3);
    draw_point(x1, y1);
    draw_point(x2, y2);
}

void draw_point(int x, int y) {
    printf("[%d, %d]", x, y);
}

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Shape s = create_shape();
        draw_shape(s, i * 100, i * 100);
    }

    return 0;
}