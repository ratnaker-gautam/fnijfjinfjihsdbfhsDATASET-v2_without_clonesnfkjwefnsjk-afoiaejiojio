//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate a random number between min and max
double rand_double(double min, double max) {
    return (rand() % 1000) * (max - min) / 999 + min;
}

// Function to calculate the area of a circle
double circle_area(double radius) {
    return M_PI * radius * radius;
}

// Function to calculate the perimeter of a circle
double circle_perimeter(double radius) {
    return 2 * M_PI * radius;
}

// Function to calculate the volume of a sphere
double sphere_volume(double radius) {
    return (4.0 / 3.0) * M_PI * radius * radius * radius;
}

// Function to calculate the surface area of a sphere
double sphere_surface_area(double radius) {
    return 4 * M_PI * radius * radius;
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random number between 1 and 10
    double random_number = rand_double(1, 10);

    // Calculate the area and perimeter of a circle with a radius of 5
    double circle_area_result = circle_area(5);
    double circle_perimeter_result = circle_perimeter(5);

    // Calculate the volume and surface area of a sphere with a radius of 7
    double sphere_volume_result = sphere_volume(7);
    double sphere_surface_area_result = sphere_surface_area(7);

    // Print the results
    printf("Random number between 1 and 10: %lf\n", random_number);
    printf("Area of a circle with radius 5: %lf\n", circle_area_result);
    printf("Perimeter of a circle with radius 5: %lf\n", circle_perimeter_result);
    printf("Volume of a sphere with radius 7: %lf\n", sphere_volume_result);
    printf("Surface area of a sphere with radius 7: %lf\n", sphere_surface_area_result);

    return 0;
}