//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 1000
#define MAX_ITER 10000

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

Circle circles[SIZE];
Point mouse;
int index;

double random_double() {
    return (double) rand() / RAND_MAX;
}

void generate_circles() {
    srand(time(NULL));
    for (index = 0; index < SIZE; index++) {
        circles[index].center.x = random_double();
        circles[index].center.y = random_double();
        circles[index].radius = sqrt(random_double());
    }
}

int is_point_inside_circle(Point point, Circle circle) {
    double distance = sqrt(pow(point.x - circle.center.x, 2) + pow(point.y - circle.center.y, 2));
    return (distance <= circle.radius);
}

void move_mouse(double dx, double dy) {
    mouse.x += dx;
    mouse.y += dy;
}

void update_mouse() {
    for (index = 0; index < SIZE; index++) {
        if (is_point_inside_circle(mouse, circles[index])) {
            printf("Mouse is inside circle %d\n", index);
            move_mouse(random_double() * 2 - mouse.x, random_double() * 2 - mouse.y);
            break;
        }
    }
}

int main() {
    generate_circles();
    srand(time(NULL));
    mouse.x = SIZE / 2;
    mouse.y = SIZE / 2;

    for (int i = 0; i < MAX_ITER; i++) {
        int inside = 0;
        for (index = 0; index < SIZE; index++) {
            if (is_point_inside_circle(mouse, circles[index])) {
                inside = 1;
                break;
            }
        }

        if (!inside) {
            double dx = 2 * (rand() % 2 ? 1 : -1) * (random_double() * 2 - 1);
            double dy = 2 * (rand() % 2 ? 1 : -1) * (random_double() * 2 - 1);
            move_mouse(dx, dy);
        }
    }

    return 0;
}