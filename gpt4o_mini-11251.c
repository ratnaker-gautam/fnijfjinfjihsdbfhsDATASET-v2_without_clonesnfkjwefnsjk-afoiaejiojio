//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: portable
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayMenu();
void calculateMonthlyPayment();
void calculateAmortizationSchedule();

int main() {
    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                calculateMonthlyPayment();
                break;
            case 2:
                calculateAmortizationSchedule();
                break;
            case 3:
                printf("Exiting the program. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

void displayMenu() {
    printf("\n--- Mortgage Calculator Menu ---\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Amortization Schedule\n");
    printf("3. Exit\n");
}

void calculateMonthlyPayment() {
    double principal, annualInterestRate, monthlyPayment, monthlyInterestRate;
    int numberOfPayments;

    printf("Enter the loan principal (amount borrowed): ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the number of payments (in months): ");
    scanf("%d", &numberOfPayments);

    monthlyInterestRate = (annualInterestRate / 100) / 12;

    if (monthlyInterestRate == 0) {
        monthlyPayment = principal / numberOfPayments;
    } else {
        monthlyPayment = (principal * monthlyInterestRate) /
                         (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    }

    printf("Your monthly payment is: %.2f\n", monthlyPayment);
}

void calculateAmortizationSchedule() {
    double principal, annualInterestRate, monthlyInterestRate;
    int numberOfPayments;
    double monthlyPayment, remainingBalance;

    printf("Enter the loan principal (amount borrowed): ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the number of payments (in months): ");
    scanf("%d", &numberOfPayments);

    monthlyInterestRate = (annualInterestRate / 100) / 12;

    if (monthlyInterestRate == 0) {
        monthlyPayment = principal / numberOfPayments;
    } else {
        monthlyPayment = (principal * monthlyInterestRate) /
                         (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    }

    printf("\n--- Amortization Schedule ---\n");
    printf("Payment\tPrincipal\tInterest\tBalance\n");

    remainingBalance = principal;

    for (int i = 1; i <= numberOfPayments; i++) {
        double interest = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;

        printf("%d\t%.2f\t%.2f\t%.2f\n", i, principalPayment, interest, remainingBalance > 0 ? remainingBalance : 0);
    }
}