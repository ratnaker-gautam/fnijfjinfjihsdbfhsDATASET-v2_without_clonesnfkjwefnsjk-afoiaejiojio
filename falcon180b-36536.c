//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: portable
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

void draw_circle(int x, int y, int r) {
    int i, j;
    for (i = 0; i <= r; i++) {
        for (j = 0; j <= r; j++) {
            if ((i - x) * (i - x) + (j - y) * (j - y) <= r * r) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_rectangle(int x, int y, int w, int h) {
    int i, j;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void draw_triangle(int x, int y, int base, int height) {
    int i;
    for (i = 0; i <= height; i++) {
        int j;
        for (j = 0; j <= i; j++) {
            if (i == 0 || i == height) {
                printf("*");
            } else if (j == 0 || j == i) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int x = 100, y = 100, r = 50, w = 100, h = 50, base = 100, height = 50;
    draw_circle(x, y, r);
    draw_rectangle(x, y, w, h);
    draw_triangle(x, y, base, height);
    return 0;
}