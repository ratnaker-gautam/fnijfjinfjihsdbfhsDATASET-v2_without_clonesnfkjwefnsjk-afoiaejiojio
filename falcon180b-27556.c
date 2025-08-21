//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
#include <float.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <complex.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Polygon;

Polygon create_polygon(int num_points) {
    Polygon polygon = {
       .points = malloc(sizeof(Point) * num_points),
       .num_points = num_points
    };

    for (int i = 0; i < num_points; i++) {
        polygon.points[i].x = rand() % 100;
        polygon.points[i].y = rand() % 100;
    }

    return polygon;
}

void print_polygon(Polygon polygon) {
    for (int i = 0; i < polygon.num_points; i++) {
        printf("(%d, %d) ", polygon.points[i].x, polygon.points[i].y);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Polygon polygon1 = create_polygon(5);
    Polygon polygon2 = create_polygon(6);

    print_polygon(polygon1);
    print_polygon(polygon2);

    return 0;
}