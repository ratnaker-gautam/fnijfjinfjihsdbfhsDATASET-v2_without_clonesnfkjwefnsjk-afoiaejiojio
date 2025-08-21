//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: minimalist
#include <stdio.h>
#include <math.h>

#define MAX_ARRAY_SIZE 100

void printMenu() {
    printf("\n--- Math Operations Menu ---\n");
    printf("1. Calculate Square Root\n");
    printf("2. Calculate Power\n");
    printf("3. Calculate Mean\n");
    printf("4. Calculate Variance\n");
    printf("5. Exit\n");
    printf("Select an option (1-5): ");
}

void calculateSquareRoot() {
    double number;
    printf("Enter a number to find the square root: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Square root of negative number is not defined.\n");
    } else {
        printf("Square root of %.2f is %.2f\n", number, sqrt(number));
    }
}

void calculatePower() {
    double base, exponent;
    printf("Enter base: ");
    scanf("%lf", &base);
    printf("Enter exponent: ");
    scanf("%lf", &exponent);
    printf("%.2f raised to the power of %.2f is %.2f\n", base, exponent, pow(base, exponent));
}

void calculateMean() {
    int n, i;
    double numbers[MAX_ARRAY_SIZE], sum = 0.0;
    printf("Enter the number of elements (max %d): ", MAX_ARRAY_SIZE);
    scanf("%d", &n);
    if (n > MAX_ARRAY_SIZE) {
        printf("Number exceeds maximum array size of %d.\n", MAX_ARRAY_SIZE);
        return;
    }
    for (i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%lf", &numbers[i]);
        sum += numbers[i];
    }
    printf("Mean of the entered numbers is %.2f\n", sum / n);
}

void calculateVariance() {
    int n, i;
    double numbers[MAX_ARRAY_SIZE], mean = 0.0, variance = 0.0, sum = 0.0;
    
    printf("Enter the number of elements (max %d): ", MAX_ARRAY_SIZE);
    scanf("%d", &n);
    if (n > MAX_ARRAY_SIZE) {
        printf("Number exceeds maximum array size of %d.\n", MAX_ARRAY_SIZE);
        return;
    }
    
    for (i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%lf", &numbers[i]);
        sum += numbers[i];
    }
    
    mean = sum / n;

    for (i = 0; i < n; i++) {
        variance += pow(numbers[i] - mean, 2);
    }
    
    variance /= n;
    
    printf("Variance of the entered numbers is %.2f\n", variance);
}

int main() {
    int choice;

    while (1) {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                calculateSquareRoot();
                break;
            case 2:
                calculatePower();
                break;
            case 3:
                calculateMean();
                break;
            case 4:
                calculateVariance();
                break;
            case 5:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid selection. Please try again.\n");
        }
    }

    return 0;
}