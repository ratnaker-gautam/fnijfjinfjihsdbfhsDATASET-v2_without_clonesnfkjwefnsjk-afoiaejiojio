//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: invasive
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\nWelcome to the Mortgage Calculator!\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Payment\n");
    printf("3. Calculate Total Interest\n");
    printf("4. Exit\n");
    printf("Choose an option (1-4): ");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
}

double calculateTotalPayment(double monthlyPayment, int years) {
    int totalPayments = years * 12;
    return monthlyPayment * totalPayments;
}

double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

void handleUserInput() {
    double principal = 0.0;
    double annualRate = 0.0;
    int years = 0;
    int choice = 0;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 4) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter the loan principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &annualRate);
                printf("Enter the term of the loan (in years): ");
                scanf("%d", &years);
                
                double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                printf("Your monthly payment will be: $%.2f\n", monthlyPayment);
                break;

            case 2:
                printf("Enter the loan principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &annualRate);
                printf("Enter the term of the loan (in years): ");
                scanf("%d", &years);
                
                monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                double totalPayment = calculateTotalPayment(monthlyPayment, years);
                printf("The total payment over %d years will be: $%.2f\n", years, totalPayment);
                break;

            case 3:
                printf("Enter the loan principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &annualRate);
                printf("Enter the term of the loan (in years): ");
                scanf("%d", &years);
                
                monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                totalPayment = calculateTotalPayment(monthlyPayment, years);
                double totalInterest = calculateTotalInterest(totalPayment, principal);
                printf("The total interest paid over %d years will be: $%.2f\n", years, totalInterest);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
}

int main() {
    handleUserInput();
    return 0;
}