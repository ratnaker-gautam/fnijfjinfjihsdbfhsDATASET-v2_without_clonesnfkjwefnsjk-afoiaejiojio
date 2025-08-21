//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

// Function prototypes
void display_menu();
void perform_operations(int choice);
void calculate_square_root();
void calculate_power();
void calculate_factorial();
void calculate_fibonacci();
void calculate_area_of_circle();
void calculate_area_of_rectangle();
void calculate_area_of_triangle();

int main() {
    int choice;

    do {
        display_menu();
        printf("Enter your choice (1-8), or 0 to exit: ");
        scanf("%d", &choice);
        perform_operations(choice);
    } while (choice != 0);

    printf("Thank you for using the Math Operations program! Goodbye!\n");
    return 0;
}

void display_menu() {
    printf("\n***** Math Operations *****\n");
    printf("1. Calculate Square Root\n");
    printf("2. Calculate Power\n");
    printf("3. Calculate Factorial\n");
    printf("4. Calculate Fibonacci\n");
    printf("5. Calculate Area of Circle\n");
    printf("6. Calculate Area of Rectangle\n");
    printf("7. Calculate Area of Triangle\n");
    printf("8. Exit\n");
}

void perform_operations(int choice) {
    switch (choice) {
        case 1:
            calculate_square_root();
            break;
        case 2:
            calculate_power();
            break;
        case 3:
            calculate_factorial();
            break;
        case 4:
            calculate_fibonacci();
            break;
        case 5:
            calculate_area_of_circle();
            break;
        case 6:
            calculate_area_of_rectangle();
            break;
        case 7:
            calculate_area_of_triangle();
            break;
        case 0:
            break;
        default:
            printf("Invalid choice! Please select a valid option.\n");
            break;
    }
}

void calculate_square_root() {
    double number;
    printf("Enter a non-negative number: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Error: Cannot calculate square root of a negative number!\n");
    } else {
        printf("Square root of %.2lf = %.2lf\n", number, sqrt(number));
    }
}

void calculate_power() {
    double base, exponent;
    printf("Enter the base number: ");
    scanf("%lf", &base);
    printf("Enter the exponent: ");
    scanf("%lf", &exponent);
    printf("%.2lf raised to the power of %.2lf = %.2lf\n", base, exponent, pow(base, exponent));
}

void calculate_factorial() {
    int num;
    unsigned long long factorial = 1;
    printf("Enter a non-negative integer: ");
    scanf("%d", &num);
    if (num < 0) {
        printf("Error: Factorial of a negative number doesn't exist!\n");
    } else {
        for(int i = 1; i <= num; ++i) {
            factorial *= i;
        }
        printf("Factorial of %d = %llu\n", num, factorial);
    }
}

void calculate_fibonacci() {
    int n;
    printf("Enter the number of Fibonacci numbers to generate: ");
    scanf("%d", &n);
    if(n < 0) {
        printf("Error: Please enter a non-negative number!\n");
        return;
    }
    printf("Fibonacci Series: ");
    int a = 0, b = 1, next;
    for(int i = 0; i < n; i++) {
        if(i <= 1)
            next = i;
        else {
            next = a + b;
            a = b;
            b = next;
        }
        printf("%d ", next);
    }
    printf("\n");
}

void calculate_area_of_circle() {
    double radius;
    printf("Enter the radius of the circle: ");
    scanf("%lf", &radius);
    if(radius < 0) {
        printf("Error: Radius cannot be negative!\n");
    } else {
        printf("Area of the Circle = %.2lf\n", M_PI * radius * radius);
    }
}

void calculate_area_of_rectangle() {
    double length, width;
    printf("Enter the length of the rectangle: ");
    scanf("%lf", &length);
    printf("Enter the width of the rectangle: ");
    scanf("%lf", &width);
    if(length < 0 || width < 0) {
        printf("Error: Length and width must be non-negative!\n");
    } else {
        printf("Area of the Rectangle = %.2lf\n", length * width);
    }
}

void calculate_area_of_triangle() {
    double base, height;
    printf("Enter the base of the triangle: ");
    scanf("%lf", &base);
    printf("Enter the height of the triangle: ");
    scanf("%lf", &height);
    if(base < 0 || height < 0) {
        printf("Error: Base and height must be non-negative!\n");
    } else {
        printf("Area of the Triangle = %.2lf\n", 0.5 * base * height);
    }
}