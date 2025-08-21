//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: active
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n=== Mortgage Calculator ===\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
    printf("===========================\n");
    printf("Choose an option: ");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void calculateAndDisplayAmortization(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    printf("\nYour Mortgage Information:\n");
    printf("Loan Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main() {
    double principal, annualRate;
    int years, option;

    while (1) {
        displayMenu();
        scanf("%d", &option);
        
        if (option == 2) {
            printf("\nThank you for using the Mortgage Calculator! Goodbye!\n");
            break;
        } else if (option == 1) {
            printf("Enter the loan amount (Principal): $");
            scanf("%lf", &principal);
            printf("Enter the annual interest rate (in %%): ");
            scanf("%lf", &annualRate);
            printf("Enter the term (in years): ");
            scanf("%d", &years);
            
            if (principal <= 0 || annualRate <= 0 || years <= 0) {
                printf("Error: Please enter positive values for the loan amount, interest rate, and term.\n");
                continue;
            }
            
            calculateAndDisplayAmortization(principal, annualRate, years);
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}