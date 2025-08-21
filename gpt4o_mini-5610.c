//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void display_menu();
void perform_addition();
void perform_subtraction();
void perform_multiplication();
void perform_division();
void perform_square_root();
void perform_power();
void perform_absolute_value();
void perform_statistics();

int main() {
    int choice;
    
    do {
        display_menu();
        printf("Enter your choice (1-9 to perform an operation, 0 to exit): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                perform_addition();
                break;
            case 2: 
                perform_subtraction();
                break;
            case 3: 
                perform_multiplication();
                break;
            case 4: 
                perform_division();
                break;
            case 5: 
                perform_square_root();
                break;
            case 6: 
                perform_power();
                break;
            case 7: 
                perform_absolute_value();
                break;
            case 8:
                perform_statistics();
                break;
            case 0: 
                printf("Exiting the program. Thank you!\n");
                break;
            default: 
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void display_menu() {
    printf("\n----- Math Operations Menu -----\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Absolute Value\n");
    printf("8. Statistical Operations\n");
    printf("0. Exit\n");
}

void perform_addition() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

void perform_subtraction() {
    double a, b;
    printf("Enter two numbers to subtract (a - b): ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

void perform_multiplication() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

void perform_division() {
    double a, b;
    printf("Enter two numbers to divide (a / b): ");
    scanf("%lf %lf", &a, &b);
    if (b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error: Division by zero is not allowed.\n");
    }
}

void perform_square_root() {
    double a;
    printf("Enter a number to find its square root: ");
    scanf("%lf", &a);
    if (a >= 0) {
        printf("Square root of %.2lf is %.2lf\n", a, sqrt(a));
    } else {
        printf("Error: Cannot compute square root of a negative number.\n");
    }
}

void perform_power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("%.2lf raised to the power of %.2lf is %.2lf\n", base, exponent, pow(base, exponent));
}

void perform_absolute_value() {
    double a;
    printf("Enter a number to find its absolute value: ");
    scanf("%lf", &a);
    printf("Absolute value of %.2lf is %.2lf\n", a, fabs(a));
}

void perform_statistics() {
    int n, i;
    double sum = 0.0, mean, variance = 0.0, stddev;
    
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    double *data = (double *)malloc(n * sizeof(double));
    
    printf("Enter the elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%lf", &data[i]);
        sum += data[i];
    }
    
    mean = sum / n;
    
    for (i = 0; i < n; i++) {
        variance += pow(data[i] - mean, 2);
    }
    variance /= n;
    stddev = sqrt(variance);

    printf("Mean: %.2lf\n", mean);
    printf("Standard Deviation: %.2lf\n", stddev);

    free(data);
}