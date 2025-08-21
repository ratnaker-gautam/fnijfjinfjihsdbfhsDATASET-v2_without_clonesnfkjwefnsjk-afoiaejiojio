//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: multivariable
#include <stdio.h>
#include <math.h>

#define PI 3.14159265

void calculateCircle(double radius) {
    double area = PI * radius * radius;
    double perimeter = 2 * PI * radius;
    printf("Circle with radius %.2f:\n", radius);
    printf("Area: %.2f\n", area);
    printf("Perimeter: %.2f\n\n", perimeter);
}

void calculateRectangle(double length, double width) {
    double area = length * width;
    double perimeter = 2 * (length + width);
    printf("Rectangle with length %.2f and width %.2f:\n", length, width);
    printf("Area: %.2f\n", area);
    printf("Perimeter: %.2f\n\n", perimeter);
}

void calculateTriangle(double base, double height) {
    double area = 0.5 * base * height;
    // For the perimeter we need all three sides. Assume an isosceles triangle for simplicity
    double side = sqrt(pow((base/2), 2) + pow(height, 2)); 
    double perimeter = side * 2 + base;
    printf("Triangle with base %.2f and height %.2f:\n", base, height);
    printf("Area: %.2f\n", area);
    printf("Perimeter: %.2f\n\n", perimeter);
}

void displayMenu() {
    printf("Choose a shape to calculate:\n");
    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Triangle\n");
    printf("4. Exit\n");
}

int main() {
    int choice;
    double radius, length, width, base, height;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the radius of the circle: ");
                scanf("%lf", &radius);
                calculateCircle(radius);
                break;

            case 2:
                printf("Enter the length of the rectangle: ");
                scanf("%lf", &length);
                printf("Enter the width of the rectangle: ");
                scanf("%lf", &width);
                calculateRectangle(length, width);
                break;

            case 3:
                printf("Enter the base of the triangle: ");
                scanf("%lf", &base);
                printf("Enter the height of the triangle: ");
                scanf("%lf", &height);
                calculateTriangle(base, height);
                break;

            case 4:
                printf("Exiting the program.\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n\n");
        }

        printf("\n");
    }

    return 0;
}