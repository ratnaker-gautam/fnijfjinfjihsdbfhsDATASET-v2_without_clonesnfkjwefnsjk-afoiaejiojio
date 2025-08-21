//Falcon2-11B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct shape {
    int x;
    int y;
    int width;
    int height;
    int radius;
} shape;

void draw_square(shape* s) {
    int side = s->width;
    int y = s->y;
    for (int x = 0; x < s->width; x++) {
        printf("*");
        for (int j = 0; j < s->height; j++) {
            printf(" ");
        }
        printf("\n");
    }
    printf("*");
    for (int j = 0; j < s->height; j++) {
        printf(" ");
    }
    printf("\n");
}

void draw_circle(shape* s) {
    int radius = s->radius;
    int y = s->y;
    for (int x = 0; x < s->width; x++) {
        int distance = sqrt((x - s->x) * (x - s->x) + (y - s->y) * (y - s->y));
        if (distance <= radius) {
            printf("*");
        } else {
            printf(" ");
        }
        for (int j = 0; j < s->height; j++) {
            printf(" ");
        }
        printf("\n");
    }
    printf("*");
    for (int j = 0; j < s->height; j++) {
        printf(" ");
    }
    printf("\n");
}

void draw_shape(shape* s) {
    int width = s->width;
    int height = s->height;
    int radius = s->radius;
    if (radius > (width * 0.5) || radius > (height * 0.5)) {
        draw_square(s);
    } else {
        draw_circle(s);
    }
}

int main() {
    shape s;
    s.x = 0;
    s.y = 0;
    s.width = 10;
    s.height = 10;
    s.radius = 5;

    draw_shape(&s);

    return 0;
}