//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: excited
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("-------------------------------------------------\n");
    printf("           WELCOME TO THE MORTGAGE CALCULATOR   \n");
    printf("-------------------------------------------------\n");
    printf("Let's help you calculate your mortgage payment!\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;

    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -totalPayments));
    return monthlyPayment;
}

void displayPaymentSchedule(double principal, double monthlyPayment, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double totalInterest = 0;
    int totalPayments = years * 12;

    printf("\n--- Payment Schedule ---\n");
    printf("Payment Number\t Principal Paid\t Interest Paid\t Remaining Balance\n");
    printf("--------------------------------------------------------------\n");

    double remainingBalance = principal;
    
    for (int i = 1; i <= totalPayments; i++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;

        if (remainingBalance < principalPayment) {
            principalPayment = remainingBalance; // Clear remaining balance
        }

        remainingBalance -= principalPayment;
        totalInterest += interestPayment;

        printf("%d\t\t %.2f\t\t %.2f\t\t %.2f\n", i, principalPayment, interestPayment, remainingBalance);
    }

    printf("--------------------------------------------------------------\n");
    printf("Total Payment: %.2f\n", monthlyPayment * totalPayments);
    printf("Total Interest: %.2f\n", totalInterest);
    printf("Total Amount Paid: %.2f\n", (monthlyPayment * totalPayments) + totalInterest);
}

int main() {
    displayWelcomeMessage();
    
    double principal;
    double annualInterestRate;
    int years;

    printf("Enter the loan amount (principal): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", &years);
    
    if (principal <= 0 || annualInterestRate <= 0 || years <= 0) {
        printf("Error: Please enter valid positive values for principal, interest rate, and years.\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    printf("\nYour Monthly Payment: %.2f\n", monthlyPayment);
    
    displayPaymentSchedule(principal, monthlyPayment, annualInterestRate, years);
    
    printf("\nThank you for using the Mortgage Calculator! \n");
    printf("-------------------------------------------------\n");
    return 0;
}