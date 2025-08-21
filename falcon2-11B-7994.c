//Falcon2-11B DATASET v1.0 Category: Geometric algorithms ; Style: light-weight
#include <stdio.h>
#include <math.h>

// Function to find the distance between two points
float distance(float x1, float y1, float x2, float y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

// Function to find the intersection point of two circles
float* findIntersection(float x1, float y1, float r1, float x2, float y2, float r2) {
    float dx = x1 - x2;
    float dy = y1 - y2;
    float d = distance(x1, y1, x2, y2);
    float discriminant = d * d - (r1 * r1 - r2 * r2);
    float t1, t2;

    // Check for no intersection
    if (discriminant < 0) {
        printf("No intersection\n");
        return NULL;
    }

    // Find the two intersection points
    t1 = (-discriminant + sqrt(discriminant)) / (2 * d);
    t2 = (-discriminant - sqrt(discriminant)) / (2 * d);

    float intersectionX = x1 + (dx * t1);
    float intersectionY = y1 + (dy * t1);

    float intersectionR = distance(intersectionX, intersectionY, x1, y1);
    float intersectionS = distance(intersectionX, intersectionY, x2, y2);

    // Choose the intersection point with the smaller radius
    if (intersectionR < intersectionS) {
        intersectionX = x1 + (dx * t2);
        intersectionY = y1 + (dy * t2);
        intersectionR = distance(intersectionX, intersectionY, x1, y1);
        intersectionS = distance(intersectionX, intersectionY, x2, y2);
    }

    // Return the intersection point and radius
    float* intersection = malloc(sizeof(float) * 3);
    intersection[0] = intersectionX;
    intersection[1] = intersectionY;
    intersection[2] = intersectionR;

    return intersection;
}

int main() {
    float x1 = 0;
    float y1 = 0;
    float r1 = 5;

    float x2 = 5;
    float y2 = 0;
    float r2 = 3;

    float* intersection = findIntersection(x1, y1, r1, x2, y2, r2);

    if (intersection!= NULL) {
        printf("Intersection at (%f, %f) with radius %f\n", intersection[0], intersection[1], intersection[2]);
    }

    return 0;
}