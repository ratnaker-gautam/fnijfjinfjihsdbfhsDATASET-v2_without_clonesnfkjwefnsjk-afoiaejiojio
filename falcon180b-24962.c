//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

void draw_circle(Circle c, int x1, int y1, int x2, int y2) {
    int x, y;
    for (x = x1; x <= x2; x++) {
        for (y = y1; y <= y2; y++) {
            if (sqrt(pow(x - c.center.x, 2) + pow(y - c.center.y, 2)) <= c.radius) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int x1, y1, x2, y2, x, y, i;
    printf("Enter the coordinates of the center of the circle: ");
    scanf("%d %d", &x1, &y1);
    printf("Enter the radius of the circle: ");
    scanf("%d", &i);
    Circle c = {.center = {x1, y1},.radius = i};
    printf("Enter the coordinates of the top-left corner of the grid: ");
    scanf("%d %d", &x1, &y1);
    printf("Enter the coordinates of the bottom-right corner of the grid: ");
    scanf("%d %d", &x2, &y2);
    for (y = y1; y <= y2; y++) {
        for (x = x1; x <= x2; x++) {
            if (sqrt(pow(x - c.center.x, 2) + pow(y - c.center.y, 2)) <= c.radius) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}