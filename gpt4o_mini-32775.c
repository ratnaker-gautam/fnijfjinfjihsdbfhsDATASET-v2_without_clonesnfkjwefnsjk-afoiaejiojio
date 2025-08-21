//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: thoughtful
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("===================================\n");
    printf("         Mortgage Calculator       \n");
    printf("===================================\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Payment\n");
    printf("3. Calculate Total Interest\n");
    printf("4. Exit\n");
    printf("===================================\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;

    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

void pause() {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

int main() {
    int choice;
    double principal, annualRate;
    int years;
    
    while (1) {
        displayMenu();

        printf("Please enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 4) {
            printf("Exiting the Mortgage Calculator. Goodbye!\n");
            break;
        }

        printf("Enter the loan principal amount: ");
        scanf("%lf", &principal);

        printf("Enter the annual interest rate (in %%): ");
        scanf("%lf", &annualRate);

        printf("Enter the number of years for the loan: ");
        scanf("%d", &years);

        if (choice == 1) {
            double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
            printf("Your monthly payment is: %.2lf\n", monthlyPayment);
        } else if (choice == 2) {
            double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
            double totalPayment = calculateTotalPayment(monthlyPayment, years);
            printf("Your total payment over %d years is: %.2lf\n", years, totalPayment);
        } else if (choice == 3) {
            double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
            double totalPayment = calculateTotalPayment(monthlyPayment, years);
            double totalInterest = calculateTotalInterest(totalPayment, principal);
            printf("Your total interest paid is: %.2lf\n", totalInterest);
        } else {
            printf("Invalid choice! Please try again.\n");
        }
        
        pause();
    }

    return 0;
}