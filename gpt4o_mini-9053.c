//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: ephemeral
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayMenu();
void calculateMortgage();
double calculateMonthlyPayment(double principal, double annualRate, int years);
double getPositiveDouble(const char *message);
int getPositiveInt(const char *message);

int main() {
    int choice;

    do {
        displayMenu();
        choice = getPositiveInt("Select an option (1-3): ");

        switch (choice) {
            case 1:
                calculateMortgage();
                break;
            case 2:
                printf("Exiting the Mortgage Calculator. Thank you!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }

    } while (choice != 2);

    return 0;
}

void displayMenu() {
    printf("\n=======================\n");
    printf("   Mortgage Calculator  \n");
    printf("=======================\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
}

void calculateMortgage() {
    double principal, annualRate;
    int years;

    printf("\n--- Calculate Monthly Payment ---\n");
    principal = getPositiveDouble("Enter loan amount (principal): $");
    annualRate = getPositiveDouble("Enter annual interest rate (in percentage): ");
    years = getPositiveInt("Enter loan term (in years): ");

    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    printf("Your monthly payment is: $%.2f\n", monthlyPayment);
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;

    if (annualRate == 0) {
        return principal / totalPayments; 
    } else {
        return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    }
}

double getPositiveDouble(const char *message) {
    double value;
    while (1) {
        printf("%s", message);
        if (scanf("%lf", &value) == 1 && value > 0) {
            while (getchar() != '\n'); // Clear the buffer
            return value;
        }
        printf("Please enter a valid positive number.\n");
        while (getchar() != '\n'); // Clear the buffer
    }
}

int getPositiveInt(const char *message) {
    int value;
    while (1) {
        printf("%s", message);
        if (scanf("%d", &value) == 1 && value > 0) {
            while (getchar() != '\n'); // Clear the buffer
            return value;
        }
        printf("Please enter a valid positive integer.\n");
        while (getchar() != '\n'); // Clear the buffer
    }
}