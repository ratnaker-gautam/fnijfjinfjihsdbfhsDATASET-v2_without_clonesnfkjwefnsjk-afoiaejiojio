//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

void displayMenu();
void calculateSquareRoot();
void calculatePower();
void calculateFactorial();
void calculateMean();
void calculateStandardDeviation();

int main() {
    int choice;
    
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                calculateSquareRoot();
                break;
            case 2:
                calculatePower();
                break;
            case 3:
                calculateFactorial();
                break;
            case 4:
                calculateMean();
                break;
            case 5:
                calculateStandardDeviation();
                break;
            case 6:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice, please select again.\n");
        }
    } while (choice != 6);

    return 0;
}

void displayMenu() {
    printf("\n=== Math Exercise Program ===\n");
    printf("1. Calculate Square Root\n");
    printf("2. Calculate Power\n");
    printf("3. Calculate Factorial\n");
    printf("4. Calculate Mean\n");
    printf("5. Calculate Standard Deviation\n");
    printf("6. Exit\n");
}

void calculateSquareRoot() {
    double number;
    printf("Enter a number to calculate its square root: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Square root of a negative number is not defined.\n");
    } else {
        printf("Square root of %.2lf is %.2lf\n", number, sqrt(number));
    }
}

void calculatePower() {
    double base, exponent;
    printf("Enter base: ");
    scanf("%lf", &base);
    printf("Enter exponent: ");
    scanf("%lf", &exponent);
    printf("%.2lf raised to the power of %.2lf is %.2lf\n", base, exponent, pow(base, exponent));
}

unsigned long long factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

void calculateFactorial() {
    int number;
    printf("Enter a number to calculate its factorial: ");
    scanf("%d", &number);
    if (number < 0) {
        printf("Factorial is not defined for negative numbers.\n");
    } else {
        printf("Factorial of %d is %llu\n", number, factorial(number));
    }
}

void calculateMean() {
    int n, i;
    double sum = 0.0, mean;
    
    printf("How many numbers do you want to enter? ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("You must enter at least one number.\n");
        return;
    }

    double numbers[MAX_SIZE];
    printf("Enter %d numbers:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%lf", &numbers[i]);
        sum += numbers[i];
    }
    
    mean = sum / n;
    printf("Mean of the entered numbers is %.2lf\n", mean);
}

void calculateStandardDeviation() {
    int n, i;
    double sum = 0.0, mean, stddev = 0.0;
    
    printf("How many numbers do you want to enter? ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("You must enter at least one number.\n");
        return;
    }

    double numbers[MAX_SIZE];
    printf("Enter %d numbers:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%lf", &numbers[i]);
        sum += numbers[i];
    }
    
    mean = sum / n;
    
    for (i = 0; i < n; i++) {
        stddev += pow(numbers[i] - mean, 2);
    }
    
    stddev = sqrt(stddev / n);
    printf("Standard deviation of the entered numbers is %.2lf\n", stddev);
}