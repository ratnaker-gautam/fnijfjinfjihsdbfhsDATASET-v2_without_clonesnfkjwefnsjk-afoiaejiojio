//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: careful
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayMenu();
void calculateMortgage();
void getInput(double* principal, double* annualRate, int* years);
double calculateMonthlyPayment(double principal, double monthlyRate, int numberOfPayments);
void displayResult(double monthlyPayment, double totalPayment, double totalInterest);

// Main function
int main() {
    int choice;

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                calculateMortgage();
                break;
            case 2:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter 1 or 2.\n");
        }
    } while (choice != 2);

    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n--- Mortgage Calculator ---\n");
    printf("1. Calculate Mortgage Payment\n");
    printf("2. Exit\n");
    printf("Please select an option (1-2): ");
}

// Function to calculate mortgage payment
void calculateMortgage() {
    double principal;
    double annualRate;
    int years;

    getInput(&principal, &annualRate, &years);

    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;

    double monthlyPayment = calculateMonthlyPayment(principal, monthlyRate, numberOfPayments);
    double totalPayment = monthlyPayment * numberOfPayments;
    double totalInterest = totalPayment - principal;

    displayResult(monthlyPayment, totalPayment, totalInterest);
}

// Function to get user input
void getInput(double* principal, double* annualRate, int* years) {
    printf("Enter loan principal amount: ");
    scanf("%lf", principal);
    printf("Enter annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    printf("Enter term of the loan in years: ");
    scanf("%d", years);
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double monthlyRate, int numberOfPayments) {
    if (monthlyRate == 0) {
        return principal / numberOfPayments; // No interest case
    }
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

// Function to display results
void displayResult(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Monthly Payment: %.2f\n", monthlyPayment);
    printf("Total Payment over the life of the loan: %.2f\n", totalPayment);
    printf("Total Interest Paid: %.2f\n", totalInterest);
}