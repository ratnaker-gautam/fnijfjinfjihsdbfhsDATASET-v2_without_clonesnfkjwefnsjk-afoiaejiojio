//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <math.h>

void displayMenu();
void calculateMonthlyPayment();
void calculateTotalPayment();
void calculateAmortizationSchedule(double principal, double annualRate, int years);
void validateInput(double *input, const char *prompt);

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
                calculateTotalPayment();
                break;
            case 3:
                double principal, annualRate;
                int years;
                validateInput(&principal, "Enter the loan principal: ");
                validateInput(&annualRate, "Enter the annual interest rate (in %): ");
                printf("Enter the number of years for the loan: ");
                scanf("%d", &years);
                calculateAmortizationSchedule(principal, annualRate, years);
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void displayMenu() {
    printf("\n=== Mortgage Calculator ===\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Payment\n");
    printf("3. Display Amortization Schedule\n");
    printf("4. Exit\n");
}

void calculateMonthlyPayment() {
    double principal, annualRate;
    int years;

    validateInput(&principal, "Enter the loan principal: ");
    validateInput(&annualRate, "Enter the annual interest rate (in %): ");
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    double monthlyRate = (annualRate / 100) / 12;
    int totalPayments = years * 12;
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));

    printf("Your monthly payment is: %.2f\n", monthlyPayment);
}

void calculateTotalPayment() {
    double principal, annualRate;
    int years;

    validateInput(&principal, "Enter the loan principal: ");
    validateInput(&annualRate, "Enter the annual interest rate (in %): ");
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    double monthlyRate = (annualRate / 100) / 12;
    int totalPayments = years * 12;
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    double totalPayment = monthlyPayment * totalPayments;

    printf("Your total payment over the life of the loan is: %.2f\n", totalPayment);
}

void calculateAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int totalPayments = years * 12;
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));

    printf("\n=== Amortization Schedule ===\n");
    printf("%-10s %-15s %-15s %-15s %-15s\n", "Payment#", "Principal Paid", "Interest Paid", "Remaining Balance", "Monthly Payment");

    double remainingBalance = principal;
    for (int i = 1; i <= totalPayments; i++) {
        double interestPaid = remainingBalance * monthlyRate;
        double principalPaid = monthlyPayment - interestPaid;
        remainingBalance -= principalPaid;

        printf("%-10d %-15.2f %-15.2f %-15.2f %.2f\n", i, principalPaid, interestPaid, remainingBalance, monthlyPayment);
    }
}

void validateInput(double *input, const char *prompt) {
    do {
        printf("%s", prompt);
        scanf("%lf", input);
        if (*input < 0) {
            printf("Input must be non-negative. Please try again.\n");
        }
    } while (*input < 0);
}