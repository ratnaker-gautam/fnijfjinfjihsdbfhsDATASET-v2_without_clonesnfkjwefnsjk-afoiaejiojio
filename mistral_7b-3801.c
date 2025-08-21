//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

typedef struct {
    double x, y;
} point;

void sierpinski(point *p, int depth, double side_length) {
    point *children[3];
    int i;

    if (depth <= 0 || side_length < 0.001)
        return;

    children[0] = (point *)malloc(sizeof(point));
    children[1] = (point *)malloc(sizeof(point));
    children[2] = (point *)malloc(sizeof(point));

    children[0]->x = p->x - side_length / 2.0;
    children[0]->y = p->y + side_length / 2.0 * sqrt(3.0) / 2.0;
    children[1]->x = p->x + side_length / 2.0;
    children[1]->y = p->y + side_length / 2.0 * sqrt(3.0) / 2.0;
    children[2]->x = p->x;
    children[2]->y = p->y;

    sierpinski(children[0], depth - 1, side_length / 2.0);
    sierpinski(children[1], depth - 1, side_length / 2.0);
    sierpinski(children[2], depth - 1, side_length / 2.0);

    free(children[0]);
    free(children[1]);
    free(children[2]);
}

int main() {
    point p;
    double side_length = 512.0;

    p.x = 256.0;
    p.y = 256.0;

    printf("P6\n%d %d\n255\n", (int)side_length, (int)side_length);

    sierpinski(&p, 4, side_length);

    for (int i = 0; i < 3 * pow(3, 4) + 1; i++) {
        double r, g, b;
        point q = {p.x + (i % (int)side_length) / side_length, p.y + (int)(i / (int)side_length) / side_length * sqrt(3.0) / 2.0};

        if (q.x < 0.0 || q.x >= side_length || q.y < 0.0 || q.y >= side_length * sqrt(3.0) / 2.0)
            continue;

        r = g = b = 255.0 * pow(0.5, 5.0 - 3.0 * log2(sqrt(pow(q.x - p.x, 2.0) + pow(q.y - p.y, 2.0)) / side_length / 2.0));

        printf("%d %d %d ", (int)(r * 255.0), (int)(g * 255.0), (int)(b * 255.0));
    }

    return 0;
}