//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 50
#define MAX_POINTS 1000

typedef struct point {
    int x;
    int y;
} Point;

int main() {
    srand(time(NULL));

    Point points[MAX_POINTS];
    int num_points = 0;

    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % WIDTH;
        points[i].y = rand() % HEIGHT;
        num_points++;
    }

    printf("Connecting %d points...\n", num_points);

    int last_x = points[0].x;
    int last_y = points[0].y;

    for (int i = 1; i < num_points; i++) {
        int dx = abs(points[i].x - last_x);
        int dy = abs(points[i].y - last_y);

        if (dx > dy) {
            for (int j = 0; j < dx; j++) {
                if (points[i].x < last_x) {
                    printf("*");
                } else {
                    printf(".");
                }
                last_x++;
            }
        } else {
            for (int j = 0; j < dy; j++) {
                if (points[i].y < last_y) {
                    printf("*");
                } else {
                    printf(".");
                }
                last_y++;
            }
        }
    }

    printf("\n");

    return 0;
}