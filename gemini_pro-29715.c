//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a function to calculate the area of a triangle given its base and height.
double triangle_area(double base, double height) {
    return 0.5 * base * height;
}

// Define a function to calculate the volume of a sphere given its radius.
double sphere_volume(double radius) {
    return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

// Define a function to calculate the surface area of a sphere given its radius.
double sphere_surface_area(double radius) {
    return 4.0 * M_PI * pow(radius, 2);
}

// Define a function to calculate the distance between two points in 3D space.
double distance_3d(double x1, double y1, double z1, double x2, double y2, double z2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2) + pow(z2 - z1, 2));
}

// Define a function to calculate the dot product of two vectors.
double dot_product(double *v1, double *v2, int n) {
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        result += v1[i] * v2[i];
    }
    return result;
}

// Define a function to calculate the cross product of two vectors.
void cross_product(double *v1, double *v2, double *result) {
    result[0] = v1[1] * v2[2] - v1[2] * v2[1];
    result[1] = v1[2] * v2[0] - v1[0] * v2[2];
    result[2] = v1[0] * v2[1] - v1[1] * v2[0];
}

// Define a function to calculate the norm of a vector.
double norm(double *v, int n) {
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        result += pow(v[i], 2);
    }
    return sqrt(result);
}

int main() {
    // Declare some variables.
    double base = 5.0;
    double height = 10.0;
    double radius = 3.0;
    double x1 = 1.0;
    double y1 = 2.0;
    double z1 = 3.0;
    double x2 = 4.0;
    double y2 = 5.0;
    double z2 = 6.0;
    double v1[] = {1.0, 2.0, 3.0};
    double v2[] = {4.0, 5.0, 6.0};
    double result[3];

    // Calculate the area of the triangle.
    double triangle_area_result = triangle_area(base, height);

    // Calculate the volume of the sphere.
    double sphere_volume_result = sphere_volume(radius);

    // Calculate the surface area of the sphere.
    double sphere_surface_area_result = sphere_surface_area(radius);

    // Calculate the distance between the two points.
    double distance_3d_result = distance_3d(x1, y1, z1, x2, y2, z2);

    // Calculate the dot product of the two vectors.
    double dot_product_result = dot_product(v1, v2, 3);

    // Calculate the cross product of the two vectors.
    cross_product(v1, v2, result);

    // Calculate the norm of the vector.
    double norm_result = norm(v1, 3);

    // Print the results.
    printf("The area of the triangle is %f.\n", triangle_area_result);
    printf("The volume of the sphere is %f.\n", sphere_volume_result);
    printf("The surface area of the sphere is %f.\n", sphere_surface_area_result);
    printf("The distance between the two points is %f.\n", distance_3d_result);
    printf("The dot product of the two vectors is %f.\n", dot_product_result);
    printf("The cross product of the two vectors is (%f, %f, %f).\n", result[0], result[1], result[2]);
    printf("The norm of the vector is %f.\n", norm_result);

    return 0;
}