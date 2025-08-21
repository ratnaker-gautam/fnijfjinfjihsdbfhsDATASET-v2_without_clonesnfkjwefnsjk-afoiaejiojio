//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265
#define MAX_INPUT 100

// Function prototypes
void calculateCircleArea();
void calculateRectangleArea();
void calculateTriangleArea();
void printMenu();

int main() {
    char choice[MAX_INPUT];

    // Main loop
    while (1) {
        printMenu();
        printf("Select a shape to calculate area (or type 'exit' to quit): ");
        fgets(choice, MAX_INPUT, stdin);
        
        // Remove newline character
        choice[strcspn(choice, "\n")] = 0;

        if (strcmp(choice, "circle") == 0) {
            calculateCircleArea();
        } else if (strcmp(choice, "rectangle") == 0) {
            calculateRectangleArea();
        } else if (strcmp(choice, "triangle") == 0) {
            calculateTriangleArea();
        } else if (strcmp(choice, "exit") == 0) {
            printf("Thank you for using the area calculator! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void printMenu() {
    printf("\n");
    printf("**********************************\n");
    printf("*        Area Calculator         *\n");
    printf("**********************************\n");
    printf("* Available Shapes:              *\n");
    printf("* - circle                        *\n");
    printf("* - rectangle                     *\n");
    printf("* - triangle                      *\n");
    printf("**********************************\n");
}

void calculateCircleArea() {
    char radiusInput[MAX_INPUT];
    double radius, area;

    printf("You have selected Circle.\n");
    printf("Please enter the radius of the circle: ");
    fgets(radiusInput, MAX_INPUT, stdin);
    radius = atof(radiusInput);

    if (radius <= 0) {
        printf("Invalid radius. Please enter a positive number.\n");
        return;
    }

    area = PI * radius * radius;
    printf("The area of the circle with radius %.2f is: %.2f\n", radius, area);
}

void calculateRectangleArea() {
    char lengthInput[MAX_INPUT], widthInput[MAX_INPUT];
    double length, width, area;

    printf("You have selected Rectangle.\n");
    printf("Please enter the length of the rectangle: ");
    fgets(lengthInput, MAX_INPUT, stdin);
    length = atof(lengthInput);
    
    printf("Please enter the width of the rectangle: ");
    fgets(widthInput, MAX_INPUT, stdin);
    width = atof(widthInput);

    if (length <= 0 || width <= 0) {
        printf("Invalid dimensions. Please enter positive numbers.\n");
        return;
    }

    area = length * width;
    printf("The area of the rectangle with length %.2f and width %.2f is: %.2f\n", length, width, area);
}

void calculateTriangleArea() {
    char baseInput[MAX_INPUT], heightInput[MAX_INPUT];
    double base, height, area;

    printf("You have selected Triangle.\n");
    printf("Please enter the base of the triangle: ");
    fgets(baseInput, MAX_INPUT, stdin);
    base = atof(baseInput);
    
    printf("Please enter the height of the triangle: ");
    fgets(heightInput, MAX_INPUT, stdin);
    height = atof(heightInput);

    if (base <= 0 || height <= 0) {
        printf("Invalid dimensions. Please enter positive numbers.\n");
        return;
    }

    area = (base * height) / 2;
    printf("The area of the triangle with base %.2f and height %.2f is: %.2f\n", base, height, area);
}