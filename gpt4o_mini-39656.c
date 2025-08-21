//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159
#define MAX_POINTS 100

typedef struct {
    float x;
    float y;
} Point;

void plot(Point p) {
    printf("Plotting point at (%.2f, %.2f)\n", p.x, p.y);
}

void surreal_circle(float radius, Point center) {
    for (float theta = 0; theta < 2 * PI; theta += 0.01) {
        Point p;
        p.x = center.x + radius * cos(theta);
        p.y = center.y + radius * sin(theta);
        plot(p);
    }
}

void surreal_square(float side, Point center) {
    Point corners[4] = {
        {center.x - side / 2, center.y - side / 2},
        {center.x + side / 2, center.y - side / 2},
        {center.x + side / 2, center.y + side / 2},
        {center.x - side / 2, center.y + side / 2}
    };
    for (int i = 0; i < 4; i++) {
        plot(corners[i]);
    }
    printf("Last echoed. The square has spoken.\n");
}

void surreal_triangle(Point a, Point b, Point c) {
    plot(a);
    plot(b);
    plot(c);
    printf("Three whispers of the triangle linger in the twilight.\n");
}

void surreal_shape(Point* points, int count) {
    for (int i = 0; i < count; i++) {
        plot(points[i]);
        if (i > 0) {
            printf("Connecting to the previous point...\n");
        }
    }
}

float random_float(float min, float max) {
    return min + (float)rand() / (float)(RAND_MAX / (max - min));
}

int main() {
    srand(time(0));
    
    Point center = {random_float(-10.0, 10.0), random_float(-10.0, 10.0)};
    float radius = random_float(1.0, 5.0);
    surreal_circle(radius, center);
    
    printf("\nA square is approaching...\n");
    float side = random_float(1.0, 3.0);
    surreal_square(side, (Point){0, 0});
    
    printf("\nA triangle joins the dance of forms...\n");
    Point a = {random_float(-5.0, 5.0), random_float(-5.0, 5.0)};
    Point b = {random_float(-5.0, 5.0), random_float(-5.0, 5.0)};
    Point c = {random_float(-5.0, 5.0), random_float(-5.0, 5.0)};
    surreal_triangle(a, b, c);
    
    printf("\nA shape, a collection of dreams...\n");
    int point_count = 5;
    Point points[MAX_POINTS];
    for (int i = 0; i < point_count; i++) {
        points[i] = (Point){
            random_float(-10.0, 10.0),
            random_float(-10.0, 10.0)
        };
    }
    surreal_shape(points, point_count);
    
    printf("\nThe whirling forms depart into the infinite abyss...\n");
    
    return 0;
}