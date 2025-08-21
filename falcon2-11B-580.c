//Falcon2-11B DATASET v1.0 Category: Geometric algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a struct to hold the coordinates of a point
struct point {
    int x;
    int y;
};

// Function to calculate the distance between two points
float distance(struct point p1, struct point p2) {
    float dx = p1.x - p2.x;
    float dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

// Function to find the intersection point of two lines
struct point findIntersection(struct point p1, struct point p2, struct point q1, struct point q2) {
    float d = distance(p1, q1) * distance(p2, q2);
    float a = distance(p1, p2) * distance(q1, q2) - distance(p1, q1) * distance(p2, q2);
    float b = distance(p1, q2) * distance(p2, q1) - distance(p1, q1) * distance(p2, q2);
    float c = distance(p1, p2) * distance(p1, q2) - distance(p1, p2) * distance(p1, q1);
    float det = b * b - 4 * a * c;
    if (det > 0) {
        float t1 = (-b - sqrt(det)) / (2 * a);
        float t2 = (-b + sqrt(det)) / (2 * a);
        if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
            float x = p1.x + t1 * (p2.x - p1.x) + t2 * (q1.x - p1.x);
            float y = p1.y + t1 * (p2.y - p1.y) + t2 * (q1.y - p1.y);
            return (struct point){x, y};
        }
    }
    return (struct point){0, 0};
}

int main() {
    struct point p1, p2, q1, q2;
    printf("Enter the coordinates of point 1 (x,y): ");
    scanf("%d%d", &p1.x, &p1.y);
    printf("Enter the coordinates of point 2 (x,y): ");
    scanf("%d%d", &p2.x, &p2.y);
    printf("Enter the coordinates of point 3 (x,y): ");
    scanf("%d%d", &q1.x, &q1.y);
    printf("Enter the coordinates of point 4 (x,y): ");
    scanf("%d%d", &q2.x, &q2.y);
    struct point intersection = findIntersection(p1, p2, q1, q2);
    printf("The intersection point is: (%d, %d)\n", intersection.x, intersection.y);
    return 0;
}