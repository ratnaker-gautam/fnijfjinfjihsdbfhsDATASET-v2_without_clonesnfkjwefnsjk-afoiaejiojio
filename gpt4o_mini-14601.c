//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: decentralized
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayMenu();
void performCalculation(int choice);
double calculateAreaOfCircle(double radius);
double calculateAreaOfRectangle(double length, double width);
double calculateAreaOfTriangle(double base, double height);
double findHypotenuse(double a, double b);
double calculateSquareRoot(double number);
double calculatePower(double base, double exponent);
void promptUserForInput(const char* prompt, double* variable);

int main() {
    int choice;

    while(1) {
        displayMenu();
        printf("Enter your choice (1-6, 0 to exit): ");
        scanf("%d", &choice);
        
        if(choice == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        }
        
        if(choice < 1 || choice > 6) {
            printf("Invalid choice. Please choose again.\n");
            continue;
        }
        
        performCalculation(choice);
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Math Menu ---\n");
    printf("1. Area of Circle\n");
    printf("2. Area of Rectangle\n");
    printf("3. Area of Triangle\n");
    printf("4. Find Hypotenuse of Right Triangle\n");
    printf("5. Calculate Square Root\n");
    printf("6. Calculate Power\n");
}

void performCalculation(int choice) {
    double result;

    switch(choice) {
        case 1: {
            double radius;
            promptUserForInput("Enter the radius of the circle: ", &radius);
            result = calculateAreaOfCircle(radius);
            printf("Area of the circle with radius %.2lf is %.2lf\n", radius, result);
            break;
        }
        case 2: {
            double length, width;
            promptUserForInput("Enter the length of the rectangle: ", &length);
            promptUserForInput("Enter the width of the rectangle: ", &width);
            result = calculateAreaOfRectangle(length, width);
            printf("Area of the rectangle with length %.2lf and width %.2lf is %.2lf\n", length, width, result);
            break;
        }
        case 3: {
            double base, height;
            promptUserForInput("Enter the base of the triangle: ", &base);
            promptUserForInput("Enter the height of the triangle: ", &height);
            result = calculateAreaOfTriangle(base, height);
            printf("Area of the triangle with base %.2lf and height %.2lf is %.2lf\n", base, height, result);
            break;
        }
        case 4: {
            double a, b;
            promptUserForInput("Enter the length of side a: ", &a);
            promptUserForInput("Enter the length of side b: ", &b);
            result = findHypotenuse(a, b);
            printf("Hypotenuse of the triangle with sides %.2lf and %.2lf is %.2lf\n", a, b, result);
            break;
        }
        case 5: {
            double number;
            promptUserForInput("Enter a number to calculate its square root: ", &number);
            result = calculateSquareRoot(number);
            printf("Square root of %.2lf is %.2lf\n", number, result);
            break;
        }
        case 6: {
            double base, exponent;
            promptUserForInput("Enter the base: ", &base);
            promptUserForInput("Enter the exponent: ", &exponent);
            result = calculatePower(base, exponent);
            printf("%.2lf to the power of %.2lf is %.2lf\n", base, exponent, result);
            break;
        }
        default:
            printf("Invalid option selected!\n");
            break;
    }
}

double calculateAreaOfCircle(double radius) {
    return M_PI * radius * radius;
}

double calculateAreaOfRectangle(double length, double width) {
    return length * width;
}

double calculateAreaOfTriangle(double base, double height) {
    return 0.5 * base * height;
}

double findHypotenuse(double a, double b) {
    return sqrt(a * a + b * b);
}

double calculateSquareRoot(double number) {
    return sqrt(number);
}

double calculatePower(double base, double exponent) {
    return pow(base, exponent);
}

void promptUserForInput(const char* prompt, double* variable) {
    printf("%s", prompt);
    scanf("%lf", variable);
}