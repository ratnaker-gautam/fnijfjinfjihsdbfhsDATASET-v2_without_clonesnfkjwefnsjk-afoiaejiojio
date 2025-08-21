//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: calm
#include <stdio.h>
#include <math.h>

void displayAmortizationSchedule(double principal, double monthlyRate, int numberOfPayments) {
    double balance = principal;
    double totalInterest = 0.0;
    
    printf("\nAmortization Schedule:\n");
    printf("Payment# \tPayment \tPrincipal \tInterest \tBalance\n");
    printf("--------------------------------------------------------\n");

    for(int i = 1; i <= numberOfPayments; i++) {
        double interest = balance * monthlyRate;
        double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;
        
        if (balance < 0) {
            balance = 0;
        }
        
        totalInterest += interest;
        
        printf("%d \t\t%.2f \t\t%.2f \t\t%.2f \t\t%.2f\n",
               i, monthlyPayment, principalPayment, interest, balance);
    }

    printf("--------------------------------------------------------\n");
    printf("Total Interest Paid: %.2f\n", totalInterest);
}

int main() {
    double principal, annualRate, monthlyRate, payment;
    int years, numberOfPayments;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount (Principal): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    monthlyRate = (annualRate / 100) / 12;

    printf("Enter the loan term (in years): ");
    scanf("%d", &years);
    numberOfPayments = years * 12;

    payment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));

    printf("\nMonthly Payment: %.2f\n", payment);

    displayAmortizationSchedule(principal, monthlyRate, numberOfPayments);

    return 0;
}