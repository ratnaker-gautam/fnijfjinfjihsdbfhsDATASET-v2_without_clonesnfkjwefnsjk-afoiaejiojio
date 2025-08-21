//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double calculateCircleArea(double radius);
double calculateRectangleArea(double length, double width);
double calculateTriangleArea(double base, double height);
double calculateSphereVolume(double radius);
double calculateCylinderVolume(double radius, double height);
void displayMenu();
void handleUserChoice(int choice);

int main() {
    int choice;
    
    while (1) {
        displayMenu();
        printf("Enter your choice (1-6, 0 to exit): ");
        scanf("%d", &choice);

        // Exit the loop if user enters 0
        if (choice == 0) {
            printf("Exiting program. Thank you!\n");
            break;
        }

        handleUserChoice(choice);
    }

    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n--- Geometry Calculator ---\n");
    printf("1. Calculate Circle Area\n");
    printf("2. Calculate Rectangle Area\n");
    printf("3. Calculate Triangle Area\n");
    printf("4. Calculate Sphere Volume\n");
    printf("5. Calculate Cylinder Volume\n");
    printf("6. Perform Calculations for Multiple Shapes\n");
    printf("0. Exit\n");
}

// Function to handle user choices
void handleUserChoice(int choice) {
    double radius, length, width, base, height, volume;

    switch (choice) {
        case 1:
            printf("Enter the radius of the circle: ");
            scanf("%lf", &radius);
            printf("Area of the circle: %.2lf\n", calculateCircleArea(radius));
            break;
        case 2:
            printf("Enter the length and width of the rectangle: ");
            scanf("%lf %lf", &length, &width);
            printf("Area of the rectangle: %.2lf\n", calculateRectangleArea(length, width));
            break;
        case 3:
            printf("Enter the base and height of the triangle: ");
            scanf("%lf %lf", &base, &height);
            printf("Area of the triangle: %.2lf\n", calculateTriangleArea(base, height));
            break;
        case 4:
            printf("Enter the radius of the sphere: ");
            scanf("%lf", &radius);
            printf("Volume of the sphere: %.2lf\n", calculateSphereVolume(radius));
            break;
        case 5:
            printf("Enter the radius and height of the cylinder: ");
            scanf("%lf %lf", &radius, &height);
            printf("Volume of the cylinder: %.2lf\n", calculateCylinderVolume(radius, height));
            break;
        case 6:
            printf("Calculating multiple shapes...\n");
            // Sample calculations for multiple shapes
            printf("Circle (radius=5): Area = %.2lf\n", calculateCircleArea(5));
            printf("Rectangle (length=4, width=6): Area = %.2lf\n", calculateRectangleArea(4, 6));
            printf("Triangle (base=3, height=5): Area = %.2lf\n", calculateTriangleArea(3, 5));
            printf("Sphere (radius=2): Volume = %.2lf\n", calculateSphereVolume(2));
            printf("Cylinder (radius=3, height=7): Volume = %.2lf\n", calculateCylinderVolume(3, 7));
            break;
        default:
            printf("Invalid choice. Please try again.\n");
    }
}

// Function to calculate the area of a circle
double calculateCircleArea(double radius) {
    return M_PI * radius * radius;
}

// Function to calculate the area of a rectangle
double calculateRectangleArea(double length, double width) {
    return length * width;
}

// Function to calculate the area of a triangle
double calculateTriangleArea(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the volume of a sphere
double calculateSphereVolume(double radius) {
    return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

// Function to calculate the volume of a cylinder
double calculateCylinderVolume(double radius, double height) {
    return M_PI * pow(radius, 2) * height;
}