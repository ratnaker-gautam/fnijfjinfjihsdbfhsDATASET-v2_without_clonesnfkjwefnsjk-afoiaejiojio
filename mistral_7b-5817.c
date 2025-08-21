//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: retro
#include <stdio.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    float x, y;
} Point;

void scale(Point p[], float factor) {
    for (int i = 0; i < MAX_POINTS; i++) {
        p[i].x *= factor;
        p[i].y *= factor;
    }
}

void translate(Point p[], float dx, float dy) {
    for (int i = 0; i < MAX_POINTS; i++) {
        p[i].x += dx;
        p[i].y += dy;
    }
}

void rotate(Point p[], float angle) {
    float radians = angle * M_PI / 180.0;
    float x_center = 0, y_center = 0;

    for (int i = 0; i < MAX_POINTS; i++) {
        float x_new = (p[i].x - x_center) * cos(radians) - (p[i].y - y_center) * sin(radians);
        float y_new = (p[i].x - x_center) * sin(radians) + (p[i].y - y_center) * cos(radians);

        p[i].x = x_new + x_center;
        p[i].y = y_new + y_center;
    }
}

int main() {
    Point points[MAX_POINTS];

    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = i * 10.0 + 50.0;
        points[i].y = pow(i, 0.5) * 50.0;
    }

    printf("Original points:\n");
    for (int i = 0; i < MAX_POINTS; i++) {
        printf("(%f, %f)\n", points[i].x, points[i].y);
    }

    printf("\nScaling points by 2:\n");
    scale(points, 2.0);
    for (int i = 0; i < MAX_POINTS; i++) {
        printf("(%f, %f)\n", points[i].x, points[i].y);
    }

    printf("\nTranslating points by (50, 50):\n");
    translate(points, 50.0, 50.0);
    for (int i = 0; i < MAX_POINTS; i++) {
        printf("(%f, %f)\n", points[i].x, points[i].y);
    }

    printf("\nRotating points by 45 degrees:\n");
    rotate(points, 45.0);
    for (int i = 0; i < MAX_POINTS; i++) {
        printf("(%f, %f)\n", points[i].x, points[i].y);
    }

    return 0;
}