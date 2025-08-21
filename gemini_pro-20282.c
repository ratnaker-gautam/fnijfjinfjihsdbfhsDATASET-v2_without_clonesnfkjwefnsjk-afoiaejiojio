//GEMINI-pro DATASET v1.0 Category: Educational ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the area of a triangle using Heron's formula
float triangle_area(float a, float b, float c) {
    float s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Function to calculate the volume of a sphere using the formula V = (4/3)πr³
float sphere_volume(float r) {
    return (4.0 / 3.0) * M_PI * pow(r, 3);
}

// Function to calculate the surface area of a cube using the formula A = 6a²
float cube_surface_area(float a) {
    return 6 * pow(a, 2);
}

// Function to calculate the volume of a cylinder using the formula V = πr²h
float cylinder_volume(float r, float h) {
    return M_PI * pow(r, 2) * h;
}

int main() {
    // Declare variables for the sides of a triangle
    float a, b, c;

    // Prompt the user to input the sides of the triangle
    printf("Enter the lengths of the sides of the triangle (separated by spaces): ");
    scanf("%f %f %f", &a, &b, &c);

    // Calculate the area of the triangle using Heron's formula
    float triangle_area_result = triangle_area(a, b, c);

    // Print the result of the triangle area calculation
    printf("The area of the triangle is: %.2f\n", triangle_area_result);

    // Declare a variable for the radius of a sphere
    float r;

    // Prompt the user to input the radius of the sphere
    printf("Enter the radius of the sphere: ");
    scanf("%f", &r);

    // Calculate the volume of the sphere using the formula V = (4/3)πr³
    float sphere_volume_result = sphere_volume(r);

    // Print the result of the sphere volume calculation
    printf("The volume of the sphere is: %.2f\n", sphere_volume_result);

    // Declare a variable for the side length of a cube
    float a_cube;

    // Prompt the user to input the side length of the cube
    printf("Enter the side length of the cube: ");
    scanf("%f", &a_cube);

    // Calculate the surface area of the cube using the formula A = 6a²
    float cube_surface_area_result = cube_surface_area(a_cube);

    // Print the result of the cube surface area calculation
    printf("The surface area of the cube is: %.2f\n", cube_surface_area_result);

    // Declare variables for the radius and height of a cylinder
    float r_cylinder, h_cylinder;

    // Prompt the user to input the radius and height of the cylinder
    printf("Enter the radius and height of the cylinder (separated by spaces): ");
    scanf("%f %f", &r_cylinder, &h_cylinder);

    // Calculate the volume of the cylinder using the formula V = πr²h
    float cylinder_volume_result = cylinder_volume(r_cylinder, h_cylinder);

    // Print the result of the cylinder volume calculation
    printf("The volume of the cylinder is: %.2f\n", cylinder_volume_result);

    return 0;
}