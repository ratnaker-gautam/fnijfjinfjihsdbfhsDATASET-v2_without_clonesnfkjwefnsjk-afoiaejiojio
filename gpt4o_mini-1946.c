//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
int getChoice();
void calculateCircle();
void calculateTriangle();
void calculateRectangle();
void calculateExponent();
void calculateSquareRoot();
void calculateLogarithm();

int main() {
    int choice;
    do {
        displayMenu();
        choice = getChoice();
        
        switch (choice) {
            case 1:
                calculateCircle();
                break;
            case 2:
                calculateTriangle();
                break;
            case 3:
                calculateRectangle();
                break;
            case 4:
                calculateExponent();
                break;
            case 5:
                calculateSquareRoot();
                break;
            case 6:
                calculateLogarithm();
                break;
            case 0:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);
    
    return 0;
}

void displayMenu() {
    printf("\n=== Select a Math Operation ===\n");
    printf("1. Calculate Area of Circle\n");
    printf("2. Calculate Area of Triangle\n");
    printf("3. Calculate Area of Rectangle\n");
    printf("4. Calculate Exponent\n");
    printf("5. Calculate Square Root\n");
    printf("6. Calculate Logarithm\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int getChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

void calculateCircle() {
    double radius, area;
    printf("Enter the radius of the circle: ");
    scanf("%lf", &radius);
    area = M_PI * radius * radius;
    printf("The area of the circle with radius %.2lf is %.2lf\n", radius, area);
}

void calculateTriangle() {
    double base, height, area;
    printf("Enter the base of the triangle: ");
    scanf("%lf", &base);
    printf("Enter the height of the triangle: ");
    scanf("%lf", &height);
    area = 0.5 * base * height;
    printf("The area of the triangle with base %.2lf and height %.2lf is %.2lf\n", base, height, area);
}

void calculateRectangle() {
    double length, width, area;
    printf("Enter the length of the rectangle: ");
    scanf("%lf", &length);
    printf("Enter the width of the rectangle: ");
    scanf("%lf", &width);
    area = length * width;
    printf("The area of the rectangle with length %.2lf and width %.2lf is %.2lf\n", length, width, area);
}

void calculateExponent() {
    double base, exponent, result;
    printf("Enter the base: ");
    scanf("%lf", &base);
    printf("Enter the exponent: ");
    scanf("%lf", &exponent);
    result = pow(base, exponent);
    printf("%.2lf raised to the power of %.2lf is %.2lf\n", base, exponent, result);
}

void calculateSquareRoot() {
    double number, result;
    printf("Enter a number to find its square root: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Error! Cannot calculate square root of a negative number.\n");
    } else {
        result = sqrt(number);
        printf("The square root of %.2lf is %.2lf\n", number, result);
    }
}

void calculateLogarithm() {
    double number, result;
    printf("Enter a positive number to find its logarithm (base e): ");
    scanf("%lf", &number);
    if (number <= 0) {
        printf("Error! Logarithm is undefined for non-positive numbers.\n");
    } else {
        result = log(number);
        printf("The natural logarithm (base e) of %.2lf is %.2lf\n", number, result);
    }
}