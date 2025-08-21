//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: active
#include <stdio.h>
#include <math.h>

void calculateMortgage(float principal, float annualInterestRate, int months) {
    float monthlyInterestRate = annualInterestRate / 100 / 12;
    float monthlyPayment;

    // Calculating the monthly payment using the formula
    if (annualInterestRate == 0) {
        monthlyPayment = principal / months; // Simple case for zero interest
    } else {
        monthlyPayment = (principal * monthlyInterestRate) /
                          (1 - pow(1 + monthlyInterestRate, -months));
    }

    printf("\nYour monthly mortgage payment is: %.2f\n", monthlyPayment);
}

void getInput(float *principal, float *annualInterestRate, int *months) {
    printf("Enter the loan amount (Principal): ");
    scanf("%f", principal);

    while (*principal <= 0) {
        printf("Please enter a valid loan amount greater than 0: ");
        scanf("%f", principal);
    }

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%f", annualInterestRate);

    while (*annualInterestRate < 0) {
        printf("Please enter a valid interest rate (0 or higher): ");
        scanf("%f", annualInterestRate);
    }

    printf("Enter the loan tenure in months: ");
    scanf("%d", months);

    while (*months <= 0) {
        printf("Please enter a valid loan tenure greater than 0 months: ");
        scanf("%d", months);
    }
}

int main() {
    float principal, annualInterestRate;
    int months;

    printf("Welcome to the Mortgage Calculator!\n");

    getInput(&principal, &annualInterestRate, &months);

    printf("\nCalculating your mortgage...\n");

    calculateMortgage(principal, annualInterestRate, months);

    float totalPayment = (annualInterestRate / 100 / 12 == 0) ?
                         principal : (principal * (annualInterestRate / 100 / 12 * months)) /
                         (1 - pow(1 + (annualInterestRate / 100 / 12), -months));

    printf("Total amount paid over the tenure: %.2f\n", totalPayment);
    printf("Total interest paid: %.2f\n", totalPayment - principal);

    printf("\nThank you for using the Mortgage Calculator! Press any key to exit.\n");
    getchar(); // To capture the newline character after the last input.
    getchar(); // Wait for the user to press a key.

    return 0;
}