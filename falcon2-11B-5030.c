//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the distance between two points in space
float calculateDistance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

// Function to calculate the time it takes to travel from one point to another
float calculateTime(float distance, float speed) {
    return distance / speed;
}

// Function to calculate the angle between two vectors
float calculateAngle(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return atan2(dy, dx);
}

int main() {
    float x1 = 0.0;
    float y1 = 0.0;
    float x2 = 0.0;
    float y2 = 0.0;
    float speed = 0.0;
    float distance = 0.0;
    float time = 0.0;
    float angle = 0.0;

    // Input coordinates and speed
    printf("Enter coordinates of point 1: ");
    scanf("%f %f", &x1, &y1);
    printf("Enter coordinates of point 2: ");
    scanf("%f %f", &x2, &y2);
    printf("Enter speed: ");
    scanf("%f", &speed);

    // Calculate distance, time, angle
    distance = calculateDistance(x1, y1, x2, y2);
    time = calculateTime(distance, speed);
    angle = calculateAngle(x1, y1, x2, y2);

    // Output results
    printf("Distance: %.2f\n", distance);
    printf("Time: %.2f\n", time);
    printf("Angle: %.2f\n", angle);

    return 0;
}