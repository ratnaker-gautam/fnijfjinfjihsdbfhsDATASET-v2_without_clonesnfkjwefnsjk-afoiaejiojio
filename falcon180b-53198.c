//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate a random number between min and max
double rand_num(double min, double max) {
    return min + (max - min) * rand() / RAND_MAX;
}

// Function to calculate the area of a circle
double circle_area(double radius) {
    return M_PI * pow(radius, 2);
}

// Function to calculate the circumference of a circle
double circle_circumference(double radius) {
    return 2 * M_PI * radius;
}

// Function to calculate the volume of a sphere
double sphere_volume(double radius) {
    return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

// Function to calculate the surface area of a sphere
double sphere_surface_area(double radius) {
    return 4 * M_PI * pow(radius, 2);
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Prompt the user for the radius of a circle
    double radius = rand_num(1, 10);
    double area = circle_area(radius);
    double circumference = circle_circumference(radius);

    printf("A circle with radius %.2f has an area of %.2f\n", radius, area);
    printf("and a circumference of %.2f.\n\n", circumference);

    // Prompt the user for the radius of a sphere
    radius = rand_num(1, 10);
    double volume = sphere_volume(radius);
    double surface_area = sphere_surface_area(radius);

    printf("A sphere with radius %.2f has a volume of %.2f\n", radius, volume);
    printf("and a surface area of %.2f.\n\n", surface_area);

    return 0;
}