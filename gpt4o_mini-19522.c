//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function Prototypes
void displayMenu();
void calculateCircleArea();
void calculateRectangleArea();
void calculateTriangleArea();
void calculateSquareRoot();
void calculatePower();
void calculateSine();
void calculateCosine();
void calculateTangent();

// Main Function
int main() {
    int choice = 0;

    while (1) {
        displayMenu();
        printf("Enter your choice (1-8, or 0 to exit): ");
        if (scanf("%d", &choice) != 1) {
            // Clear the input buffer in case of invalid input
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                calculateCircleArea();
                break;
            case 2:
                calculateRectangleArea();
                break;
            case 3:
                calculateTriangleArea();
                break;
            case 4:
                calculateSquareRoot();
                break;
            case 5:
                calculatePower();
                break;
            case 6:
                calculateSine();
                break;
            case 7:
                calculateCosine();
                break;
            case 8:
                calculateTangent();
                break;
            case 0:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}

// Function to display the menu options
void displayMenu() {
    printf("\n--- Math Operations Menu ---\n");
    printf("1. Calculate Circle Area\n");
    printf("2. Calculate Rectangle Area\n");
    printf("3. Calculate Triangle Area\n");
    printf("4. Calculate Square Root\n");
    printf("5. Calculate Power\n");
    printf("6. Calculate Sine\n");
    printf("7. Calculate Cosine\n");
    printf("8. Calculate Tangent\n");
}

// Function to calculate the area of a circle
void calculateCircleArea() {
    double radius;
    printf("Enter the radius of the circle: ");
    scanf("%lf", &radius);
    if (radius < 0) {
        printf("Radius cannot be negative.\n");
        return;
    }
    double area = M_PI * radius * radius;
    printf("Area of the circle: %.2lf\n", area);
}

// Function to calculate the area of a rectangle
void calculateRectangleArea() {
    double length, width;
    printf("Enter the length of the rectangle: ");
    scanf("%lf", &length);
    printf("Enter the width of the rectangle: ");
    scanf("%lf", &width);
    if (length < 0 || width < 0) {
        printf("Length and width cannot be negative.\n");
        return;
    }
    double area = length * width;
    printf("Area of the rectangle: %.2lf\n", area);
}

// Function to calculate the area of a triangle
void calculateTriangleArea() {
    double base, height;
    printf("Enter the base of the triangle: ");
    scanf("%lf", &base);
    printf("Enter the height of the triangle: ");
    scanf("%lf", &height);
    if (base < 0 || height < 0) {
        printf("Base and height cannot be negative.\n");
        return;
    }
    double area = 0.5 * base * height;
    printf("Area of the triangle: %.2lf\n", area);
}

// Function to calculate the square root of a number
void calculateSquareRoot() {
    double number;
    printf("Enter a number: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Cannot calculate square root of negative number.\n");
        return;
    }
    double result = sqrt(number);
    printf("Square root of %.2lf: %.2lf\n", number, result);
}

// Function to calculate power of a number
void calculatePower() {
    double base, exponent;
    printf("Enter the base: ");
    scanf("%lf", &base);
    printf("Enter the exponent: ");
    scanf("%lf", &exponent);
    double result = pow(base, exponent);
    printf("%.2lf raised to the power of %.2lf: %.2lf\n", base, exponent, result);
}

// Function to calculate the sine of an angle
void calculateSine() {
    double angle;
    printf("Enter an angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0);  // Convert to radians
    double result = sin(angle);
    printf("Sine of the angle: %.2lf\n", result);
}

// Function to calculate the cosine of an angle
void calculateCosine() {
    double angle;
    printf("Enter an angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0);  // Convert to radians
    double result = cos(angle);
    printf("Cosine of the angle: %.2lf\n", result);
}

// Function to calculate the tangent of an angle
void calculateTangent() {
    double angle;
    printf("Enter an angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0);  // Convert to radians
    double result = tan(angle);
    printf("Tangent of the angle: %.2lf\n", result);
}