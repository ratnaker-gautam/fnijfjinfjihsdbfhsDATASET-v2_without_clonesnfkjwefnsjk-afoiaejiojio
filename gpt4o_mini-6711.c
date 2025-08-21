//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <math.h>

#define MAX_LOANS 100

// Function prototypes
void displayMenu();
void calculateMonthlyPayment(double principal, double annualRate, int years);
void getInput(double *principal, double *annualRate, int *years);
void printAmortizationSchedule(double principal, double annualRate, int years);

int main() {
    int choice;
    double principal, annualRate;
    int years;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                getInput(&principal, &annualRate, &years);
                calculateMonthlyPayment(principal, annualRate, years);
                break;
            case 2:
                getInput(&principal, &annualRate, &years);
                printAmortizationSchedule(principal, annualRate, years);
                break;
            case 0:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);

    return 0;
}

void displayMenu() {
    printf("\nMortgage Calculator Menu:\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Print Amortization Schedule\n");
    printf("0. Exit\n");
}

void calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment;

    if (annualRate == 0) {
        monthlyPayment = principal / totalPayments;
    } else {
        monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    }

    printf("Monthly Payment: %.2f\n", monthlyPayment);
}

void getInput(double *principal, double *annualRate, int *years) {
    printf("Enter the loan amount (principal): ");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

void printAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment;

    if (annualRate == 0) {
        monthlyPayment = principal / totalPayments;
    } else {
        monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    }

    double remainingBalance = principal;

    printf("\nAmortization Schedule:\n");
    printf("Payment #\tPayment\t\tPrincipal\tInterest\tRemaining Balance\n");

    for (int i = 1; i <= totalPayments; i++) {
        double interestPayment = remainingBalance * monthlyRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", 
                i, monthlyPayment, principalPayment, interestPayment, remainingBalance);
    }
}