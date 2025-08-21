//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>
#include <math.h>

void greetUser() {
    printf("🌟 Welcome to the Happy Mortgage Calculator! 🌟\n");
    printf("Let’s calculate your future happiness with the perfect mortgage!\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

void displayPaymentSchedule(double principal, double annualInterestRate, int numberOfPayments, double monthlyPayment) {
    printf("\n🎉 Here is your Payment Schedule 🎉\n");
    printf("-------------------------------------------------\n");
    printf("Payment #\tPrincipal  \tInterest   \tTotal Payment\n");
    printf("-------------------------------------------------\n");

    double remainingBalance = principal;
    double totalInterestPaid = 0.0;
    
    for (int i = 1; i <= numberOfPayments; i++) {
        double monthlyInterest = (remainingBalance * annualInterestRate / 100 / 12);
        double principalPayment = monthlyPayment - monthlyInterest;
        remainingBalance -= principalPayment;
        totalInterestPaid += monthlyInterest;
        
        printf("%-10d\t$%.2f\t\t$%.2f\t\t$%.2f\n", i, principalPayment, monthlyInterest, monthlyPayment);
    }
    
    printf("-------------------------------------------------\n");
    printf("Total Interest Paid: $%.2f\n", totalInterestPaid);
}

int main() {
    greetUser();

    double principal;
    double annualInterestRate;
    int years;

    printf("Please enter the total loan amount (Principal): $");
    scanf("%lf", &principal);
    printf("Please enter the annual interest rate (in percent): ");
    scanf("%lf", &annualInterestRate);
    printf("Please enter the loan term (in years): ");
    scanf("%d", &years);

    int numberOfPayments = years * 12;
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);

    printf("\n🤗 Your estimated monthly payment is: $%.2f\n\n", monthlyPayment);
    
    displayPaymentSchedule(principal, annualInterestRate, numberOfPayments, monthlyPayment);

    printf("\n🎈 Thank you for using the Happy Mortgage Calculator! 🎈\n");
    printf("May your mortgage bring you joy and bliss! Happy Home Owning! 🏡\n");
    
    return 0;
}