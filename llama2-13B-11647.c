//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the closest point on a line segment to a point
int closest_point(float x1, float y1, float x2, float y2, float x, float y) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float len = sqrt(dx * dx + dy * dy);
    float u = (x - x1) / len;
    float v = (y - y1) / len;
    if (u < 0) {
        u = 0;
    } else if (u > 1) {
        u = 1;
    }
    if (v < 0) {
        v = 0;
    } else if (v > 1) {
        v = 1;
    }
    return (int)round(x1 + u * dx + v * dy);
}

// Function to calculate the distance between two points
float distance(float x1, float y1, float x2, float y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// Function to draw a line segment on the screen
void draw_line(float x1, float y1, float x2, float y2, int color) {
    printf("Drawing line segment from (%f, %f) to (%f, %f)\n", x1, y1, x2, y2);
    for (float x = x1; x <= x2; x++) {
        for (float y = y1; y <= y2; y++) {
            printf("%c", (color == 1) ? 'O' : ' ');
        }
        printf("\n");
    }
}

// Function to draw a circle on the screen
void draw_circle(float x, float y, float radius, int color) {
    printf("Drawing circle at (%f, %f) with radius %f\n", x, y, radius);
    for (float x = x - radius; x <= x + radius; x++) {
        for (float y = y - radius; y <= y + radius; y++) {
            printf("%c", (color == 1) ? 'O' : ' ');
        }
        printf("\n");
    }
}

// Function to calculate the intersection point of two line segments
float intersection(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) {
    float u1, u2, v1, v2;
    u1 = (x2 - x1) / (y2 - y1);
    u2 = (x3 - x4) / (y3 - y4);
    v1 = (y2 - y1) / (x2 - x1);
    v2 = (y3 - y4) / (x3 - x4);
    float denom = u1 * v2 - u2 * v1;
    if (denom == 0) {
        return -1;
    }
    float x = (u2 * x1 + u1 * x2) / denom;
    float y = (v2 * y1 + v1 * y2) / denom;
    return x;
}

int main() {
    float x1 = 100;
    float y1 = 50;
    float x2 = 200;
    float y2 = 150;
    float x3 = 300;
    float y3 = 250;
    float x4 = 400;
    float y4 = 350;
    int color = 1;

    // Draw line segment from (x1, y1) to (x2, y2)
    draw_line(x1, y1, x2, y2, color);

    // Draw line segment from (x3, y3) to (x4, y4)
    draw_line(x3, y3, x4, y4, color);

    // Calculate the intersection point of the two line segments
    float intersection_point = intersection(x1, y1, x2, y2, x3, y3, x4, y4);

    // Draw a circle at the intersection point
    draw_circle(intersection_point, intersection_point, 50, color);

    return 0;
}