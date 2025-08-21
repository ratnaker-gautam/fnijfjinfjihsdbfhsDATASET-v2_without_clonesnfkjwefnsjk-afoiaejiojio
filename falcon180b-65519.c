//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: future-proof
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function to generate a random number between min and max
double rand_num(double min, double max) {
    return (double)rand() / RAND_MAX * (max - min) + min;
}

// Function to calculate the area of a triangle given its base and height
double triangle_area(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the volume of a sphere given its radius
double sphere_volume(double radius) {
    return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

// Function to calculate the surface area of a sphere given its radius
double sphere_surface_area(double radius) {
    return 4 * M_PI * pow(radius, 2);
}

// Function to calculate the distance between two points in 3D space
double distance_3d(double x1, double y1, double z1, double x2, double y2, double z2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    double dz = z2 - z1;
    return sqrt(pow(dx, 2) + pow(dy, 2) + pow(dz, 2));
}

int main() {
    // Generate 10 random numbers between 0 and 100
    for (int i = 0; i < 10; i++) {
        double num = rand_num(0, 100);
        printf("Random number %d: %.2f\n", i+1, num);
    }

    // Calculate the area of a triangle with base 10 and height 5
    double base = 10;
    double height = 5;
    double area = triangle_area(base, height);
    printf("The area of the triangle is: %.2f\n", area);

    // Calculate the volume and surface area of a sphere with radius 3
    double radius = 3;
    double volume = sphere_volume(radius);
    double surface_area = sphere_surface_area(radius);
    printf("The volume of the sphere is: %.2f\n", volume);
    printf("The surface area of the sphere is: %.2f\n", surface_area);

    // Calculate the distance between two points in 3D space
    double x1 = 1;
    double y1 = 2;
    double z1 = 3;
    double x2 = 4;
    double y2 = 5;
    double z2 = 6;
    double distance = distance_3d(x1, y1, z1, x2, y2, z2);
    printf("The distance between the two points is: %.2f\n", distance);

    return 0;
}