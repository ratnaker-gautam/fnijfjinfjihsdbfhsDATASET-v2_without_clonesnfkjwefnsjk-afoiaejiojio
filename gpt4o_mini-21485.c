//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: realistic
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("*****************************\n");
    printf("* Welcome to the Mortgage     *\n");
    printf("* Calculator                  *\n");
    printf("*****************************\n\n");
}

void calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;

    double monthlyPayment = (principal * monthlyInterestRate) /
                            (1 - pow(1 + monthlyInterestRate, -totalPayments));
    
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
}

void calculateAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment = (principal * monthlyInterestRate) /
                            (1 - pow(1 + monthlyInterestRate, -totalPayments));

    printf("\nAmortization Schedule:\n");
    printf("--------------------------------------------------------\n");
    printf("| Payment No | Principal Paid | Interest Paid | Remaining Balance |\n");
    printf("--------------------------------------------------------\n");

    double remainingBalance = principal;

    for (int paymentNumber = 1; paymentNumber <= totalPayments; paymentNumber++) {
        double interestPaid = remainingBalance * monthlyInterestRate;
        double principalPaid = monthlyPayment - interestPaid;
        remainingBalance -= principalPaid;

        printf("| %-11d | $%-14.2f | $%-12.2f | $%-16.2f |\n",
               paymentNumber, principalPaid, interestPaid, remainingBalance);
    }
    printf("--------------------------------------------------------\n");
}

int main() {
    displayWelcomeMessage();
    
    double principal;
    double annualInterestRate;
    int years;

    printf("Enter the loan principal amount ($): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (%%): ");
    scanf("%lf", &annualInterestRate);

    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    if(principal <= 0 || annualInterestRate < 0 || years <= 0) {
        printf("Invalid input! Please enter positive values for principal, interest rate, and years.\n");
        return 1;
    }

    calculateMonthlyPayment(principal, annualInterestRate, years);
    calculateAmortizationSchedule(principal, annualInterestRate, years);

    printf("\nThank you for using the Mortgage Calculator!\n");
    return 0;
}