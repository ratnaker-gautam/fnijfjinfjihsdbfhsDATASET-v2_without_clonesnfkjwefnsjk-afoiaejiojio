//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function prototypes
double calculate_area(double radius);
double calculate_circumference(double radius);
double calculate_volume(double radius, double height);
double calculate_surface_area(double radius, double height);

// Main function
int main() {
    double radius, height;
    char choice;

    printf("Enter the radius of the sphere: ");
    scanf("%lf", &radius);

    printf("Enter the height of the cylinder: ");
    scanf("%lf", &height);

    printf("Enter your choice:\n");
    printf("A - Calculate area\n");
    printf("C - Calculate circumference\n");
    printf("V - Calculate volume\n");
    printf("S - Calculate surface area\n");
    scanf(" %c", &choice);

    switch(choice) {
        case 'A':
        case 'a':
            printf("The area of the sphere is: %.2lf\n", calculate_area(radius));
            break;
        case 'C':
        case 'c':
            printf("The circumference of the sphere is: %.2lf\n", calculate_circumference(radius));
            break;
        case 'V':
        case 'v':
            printf("The volume of the cylinder is: %.2lf\n", calculate_volume(radius, height));
            break;
        case 'S':
        case's':
            printf("The surface area of the cylinder is: %.2lf\n", calculate_surface_area(radius, height));
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}

// Function to calculate the area of a sphere
double calculate_area(double radius) {
    return 4 * PI * pow(radius, 2);
}

// Function to calculate the circumference of a sphere
double calculate_circumference(double radius) {
    return 2 * PI * radius;
}

// Function to calculate the volume of a cylinder
double calculate_volume(double radius, double height) {
    return PI * pow(radius, 2) * height;
}

// Function to calculate the surface area of a cylinder
double calculate_surface_area(double radius, double height) {
    return 2 * PI * radius * height + 2 * PI * pow(radius, 2);
}