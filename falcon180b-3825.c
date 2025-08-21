//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

void init_circle(Circle* circle, int x, int y, int radius) {
    circle->center.x = x;
    circle->center.y = y;
    circle->radius = radius;
}

int is_point_in_circle(Circle circle, Point point) {
    double distance = sqrt(pow(circle.center.x - point.x, 2) + pow(circle.center.y - point.y, 2));
    if(distance <= circle.radius) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));

    int num_circles = rand() % 10 + 1;
    Circle circles[num_circles];

    for(int i = 0; i < num_circles; i++) {
        int x = rand() % 500 + 1;
        int y = rand() % 500 + 1;
        int radius = rand() % 100 + 1;

        init_circle(&circles[i], x, y, radius);
    }

    int num_points = rand() % 100 + 1;
    Point points[num_points];

    for(int i = 0; i < num_points; i++) {
        int x = rand() % 500 + 1;
        int y = rand() % 500 + 1;

        points[i].x = x;
        points[i].y = y;
    }

    int num_inside = 0;

    for(int i = 0; i < num_points; i++) {
        for(int j = 0; j < num_circles; j++) {
            if(is_point_in_circle(circles[j], points[i])) {
                num_inside++;
                break;
            }
        }
    }

    printf("There are %d points inside the circles.\n", num_inside);

    return 0;
}