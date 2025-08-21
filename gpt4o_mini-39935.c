//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <math.h>

#define MAX_YEARS 30

// Function prototypes
void showMenu();
void calculateMonthlyPayment();
double calculateMortgage(double principal, double annualRate, int years);

int main() {
    int choice;

    do {
        showMenu();
        printf("Enter your choice (1-%d): ", MAX_YEARS + 1);
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                calculateMonthlyPayment();
                break;
            case MAX_YEARS + 1:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != MAX_YEARS + 1);

    return 0;
}

void showMenu() {
    printf("\n--- Mortgage Calculator Menu ---\n");
    printf("1. Calculate Monthly Payment\n");
    printf("... (up to %d for calculating monthly payment)\n", MAX_YEARS);
    printf("%d. Exit\n", MAX_YEARS + 1);
}

void calculateMonthlyPayment() {
    double principal;
    double annualRate;
    int years;

    printf("Enter the loan principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annualRate);

    printf("Enter the loan term in years (up to %d years): ", MAX_YEARS);
    scanf("%d", &years);
    
    // Input validation
    if (principal <= 0 || annualRate < 0 || years <= 0 || years > MAX_YEARS) {
        printf("Invalid input. Please enter positive values and ensure the loan term is within limits.\n");
        return;
    }

    double monthlyPayment = calculateMortgage(principal, annualRate, years);
    printf("Your monthly payment is: %.2lf\n", monthlyPayment);
}

double calculateMortgage(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int numberOfPayments = years * 12;
    
    // Mortgage calculation formula
    double monthlyPayment;
    if (annualRate == 0) { // Handle case with zero interest rate
        monthlyPayment = principal / numberOfPayments;
    } else {
        monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    }
    
    return monthlyPayment;
}