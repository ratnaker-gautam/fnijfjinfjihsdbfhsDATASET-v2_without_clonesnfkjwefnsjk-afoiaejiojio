//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: genius
#include <stdio.h>
#include <math.h>

void displayInstructions() {
    printf("─────────────────────────────────────────────\n");
    printf("           Mortgage Calculator               \n");
    printf("─────────────────────────────────────────────\n");
    printf("This program will help you calculate your monthly mortgage payments.\n");
    printf("Please enter the following information:\n");
    printf("1. Principal Amount (Loan amount)\n");
    printf("2. Annual Interest Rate (in percentage)\n");
    printf("3. Loan Term (in years)\n");
    printf("─────────────────────────────────────────────\n");
}

void calculateMonthlyPayment(double principal, double annualRate, int loanTerm) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = loanTerm * 12;
    
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    printf("The monthly payment for your mortgage is: $%.2f\n", monthlyPayment);
}

void displayAmortizationSchedule(double principal, double annualRate, int loanTerm) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = loanTerm * 12;

    printf("\nAmortization Schedule:\n");
    printf("Month\tPrincipal\tInterest\tRemaining Balance\n");

    double remainingBalance = principal;

    for (int month = 1; month <= numberOfPayments; month++) {
        double interestPayment = remainingBalance * monthlyRate;
        double principalPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
        principalPayment -= interestPayment;

        remainingBalance -= principalPayment;

        printf("%d\t$%.2f\t\t$%.2f\t\t$%.2f\n", month, principalPayment, interestPayment, remainingBalance);
    }
}

int main() {
    double principal;
    double annualRate;
    int loanTerm;

    displayInstructions();
    
    printf("Enter the Principal Amount: ");
    scanf("%lf", &principal);

    printf("Enter the Annual Interest Rate (in percentage): ");
    scanf("%lf", &annualRate);

    printf("Enter the Loan Term (in years): ");
    scanf("%d", &loanTerm);

    calculateMonthlyPayment(principal, annualRate, loanTerm);
    displayAmortizationSchedule(principal, annualRate, loanTerm);
    
    printf("─────────────────────────────────────────────\n");
    printf("Thank you for using the Mortgage Calculator! Goodbye!\n");
    
    return 0;
}