//GEMINI-pro DATASET v1.0 Category: Educational ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define a structure to represent a point in 3D space.
typedef struct {
    double x;
    double y;
    double z;
} Point3D;

// Define a structure to represent a sphere in 3D space.
typedef struct {
    Point3D center;
    double radius;
} Sphere;

// Define a function to generate a random point within a sphere.
Point3D random_point_in_sphere(Sphere sphere) {
    // Generate a random point within a cube that contains the sphere.
    Point3D point;
    point.x = (rand() / (double)RAND_MAX) * 2 * sphere.radius - sphere.radius;
    point.y = (rand() / (double)RAND_MAX) * 2 * sphere.radius - sphere.radius;
    point.z = (rand() / (double)RAND_MAX) * 2 * sphere.radius - sphere.radius;

    // Check if the point is within the sphere.
    if (point.x * point.x + point.y * point.y + point.z * point.z > sphere.radius * sphere.radius) {
        // If the point is not within the sphere, generate a new point.
        return random_point_in_sphere(sphere);
    }

    // Return the point.
    return point;
}

// Define a function to calculate the volume of a sphere.
double volume_of_sphere(Sphere sphere) {
    // The volume of a sphere is given by the formula:
    //
    // V = (4/3) * pi * r^3
    //
    // where r is the radius of the sphere.

    return (4.0 / 3.0) * M_PI * pow(sphere.radius, 3);
}

// Define a function to calculate the surface area of a sphere.
double surface_area_of_sphere(Sphere sphere) {
    // The surface area of a sphere is given by the formula:
    //
    // A = 4 * pi * r^2
    //
    // where r is the radius of the sphere.

    return 4.0 * M_PI * pow(sphere.radius, 2);
}

// Define a main function to test the program.
int main() {
    // Initialize a random number generator.
    srand(time(NULL));

    // Define a sphere.
    Sphere sphere;
    sphere.center.x = 0.0;
    sphere.center.y = 0.0;
    sphere.center.z = 0.0;
    sphere.radius = 1.0;

    // Generate 1000 random points within the sphere.
    Point3D points[1000];
    for (int i = 0; i < 1000; i++) {
        points[i] = random_point_in_sphere(sphere);
    }

    // Calculate the volume of the sphere.
    double volume = volume_of_sphere(sphere);

    // Calculate the surface area of the sphere.
    double surface_area = surface_area_of_sphere(sphere);

    // Print the results.
    printf("Volume: %.2f\n", volume);
    printf("Surface area: %.2f\n", surface_area);

    return 0;
}