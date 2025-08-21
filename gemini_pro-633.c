//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the area of a triangle given the lengths of its three sides
double triangle_area(double a, double b, double c) {
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Function to calculate the volume of a sphere given its radius
double sphere_volume(double r) {
    return (4 / 3) * M_PI * pow(r, 3);
}

// Function to calculate the surface area of a sphere given its radius
double sphere_surface_area(double r) {
    return 4 * M_PI * pow(r, 2);
}

// Function to calculate the distance between two points in 3D space
double distance_3d(double x1, double y1, double z1, double x2, double y2, double z2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2) + pow(z2 - z1, 2));
}

// Function to calculate the cross product of two vectors in 3D space
double cross_product(double x1, double y1, double z1, double x2, double y2, double z2) {
    double x = y1 * z2 - y2 * z1;
    double y = z1 * x2 - z2 * x1;
    double z = x1 * y2 - x2 * y1;
    return sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));
}

// Function to calculate the dot product of two vectors in 3D space
double dot_product(double x1, double y1, double z1, double x2, double y2, double z2) {
    return x1 * x2 + y1 * y2 + z1 * z2;
}

// Function to calculate the angle between two vectors in 3D space
double angle_between_vectors(double x1, double y1, double z1, double x2, double y2, double z2) {
    double dot = dot_product(x1, y1, z1, x2, y2, z2);
    double mag1 = sqrt(pow(x1, 2) + pow(y1, 2) + pow(z1, 2));
    double mag2 = sqrt(pow(x2, 2) + pow(y2, 2) + pow(z2, 2));
    return acos(dot / (mag1 * mag2));
}

// Function to calculate the projection of one vector onto another in 3D space
double projection_onto_vector(double x1, double y1, double z1, double x2, double y2, double z2) {
    double dot = dot_product(x1, y1, z1, x2, y2, z2);
    double mag2 = sqrt(pow(x2, 2) + pow(y2, 2) + pow(z2, 2));
    return dot / mag2;
}

// Function to calculate the reflection of one vector about another in 3D space
double reflection_about_vector(double x1, double y1, double z1, double x2, double y2, double z2) {
    double dot = dot_product(x1, y1, z1, x2, y2, z2);
    double mag2 = sqrt(pow(x2, 2) + pow(y2, 2) + pow(z2, 2));
    return 2 * dot / mag2 - x1;
}

int main() {
    // Example usage of the functions
    double a = 3;
    double b = 4;
    double c = 5;
    double triangle_area_result = triangle_area(a, b, c);
    printf("Area of triangle with sides %lf, %lf, %lf: %lf\n", a, b, c, triangle_area_result);

    double r = 2;
    double sphere_volume_result = sphere_volume(r);
    printf("Volume of sphere with radius %lf: %lf\n", r, sphere_volume_result);

    double sphere_surface_area_result = sphere_surface_area(r);
    printf("Surface area of sphere with radius %lf: %lf\n", r, sphere_surface_area_result);

    double x1 = 1;
    double y1 = 2;
    double z1 = 3;
    double x2 = 4;
    double y2 = 5;
    double z2 = 6;
    double distance_3d_result = distance_3d(x1, y1, z1, x2, y2, z2);
    printf("Distance between points (%lf, %lf, %lf) and (%lf, %lf, %lf): %lf\n", x1, y1, z1, x2, y2, z2, distance_3d_result);

    double cross_product_result = cross_product(x1, y1, z1, x2, y2, z2);
    printf("Cross product of vectors (%lf, %lf, %lf) and (%lf, %lf, %lf): %lf\n", x1, y1, z1, x2, y2, z2, cross_product_result);

    double dot_product_result = dot_product(x1, y1, z1, x2, y2, z2);
    printf("Dot product of vectors (%lf, %lf, %lf) and (%lf, %lf, %lf): %lf\n", x1, y1, z1, x2, y2, z2, dot_product_result);

    double angle_between_vectors_result = angle_between_vectors(x1, y1, z1, x2, y2, z2);
    printf("Angle between vectors (%lf, %lf, %lf) and (%lf, %lf, %lf): %lf degrees\n", x1, y1, z1, x2, y2, z2, angle_between_vectors_result * 180 / M_PI);

    double projection_onto_vector_result = projection_onto_vector(x1, y1, z1, x2, y2, z2);
    printf("Projection of vector (%lf, %lf, %lf) onto vector (%lf, %lf, %lf): %lf\n", x1, y1, z1, x2, y2, z2, projection_onto_vector_result);

    double reflection_about_vector_result = reflection_about_vector(x1, y1, z1, x2, y2, z2);
    printf("Reflection of vector (%lf, %lf, %lf) about vector (%lf, %lf, %lf): %lf\n", x1, y1, z1, x2, y2, z2, reflection_about_vector_result);

    return 0;
}