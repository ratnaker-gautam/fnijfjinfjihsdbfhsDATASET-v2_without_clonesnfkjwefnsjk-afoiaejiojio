//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Shape;

void generate_points(Shape *shape) {
    srand(time(NULL));
    shape->points = (Point *)malloc(MAX_SIZE * sizeof(Point));
    shape->num_points = 0;

    for (int i = 0; i < MAX_SIZE; i++) {
        Point point;
        point.x = rand() % MAX_SIZE;
        point.y = rand() % MAX_SIZE;

        if (!check_collision(shape, &point)) {
            add_point(shape, &point);
        }
    }
}

void add_point(Shape *shape, Point *point) {
    shape->points[shape->num_points] = *point;
    shape->num_points++;
}

int check_collision(Shape *shape, Point *point) {
    for (int i = 0; i < shape->num_points; i++) {
        if (shape->points[i].x == point->x && shape->points[i].y == point->y) {
            return 1;
        }
    }

    return 0;
}

int main() {
    Shape heart;
    generate_points(&heart);

    for (int i = 0; i < heart.num_points; i++) {
        printf("(%d, %d)\n", heart.points[i].x, heart.points[i].y);
    }

    return 0;
}