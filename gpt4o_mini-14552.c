//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <math.h>

// Function prototypes
double calculateMonthlyPayment(double principal, double annualInterestRate, int years);
void displayAmortizationSchedule(double principal, double annualInterestRate, int years, double monthlyPayment);

int main() {
    double principal, annualInterestRate, monthlyPayment;
    int years;

    // Introduction
    printf("🏡 Welcome to the Amazing Mortgage Calculator! 🏡\n");
    printf("Let's embark on a journey to understand your dream home financing!\n\n");

    // User input
    printf("What is the principal amount of your loan? (e.g., 200000 for $200,000): ");
    scanf("%lf", &principal);

    printf("What is the annual interest rate? (in percentage, e.g., 3.5 for 3.5%%): ");
    scanf("%lf", &annualInterestRate);

    printf("Over how many years do you plan to pay off this loan? (e.g., 30): ");
    scanf("%d", &years);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);

    // Display results
    printf("\n🎉 Your estimated monthly payment is: $%.2f\n", monthlyPayment);
    printf("Now, let’s see your amortization schedule!\n");

    // Display amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, years, monthlyPayment);
    
    printf("\nThank you for using the Amazing Mortgage Calculator! Good luck with your new home! 🏠✨\n");
    
    return 0;
}

// Function to calculate the monthly payment based on the mortgage formula
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int totalPayments = years * 12;

    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
}

// Function to display the amortization schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int years, double monthlyPayment) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    double remainingBalance = principal;

    printf("\n📅 Amortization Schedule 🎓\n");
    printf("--------------------------------------------------------------\n");
    printf("| Payment No. | Principal Paid | Interest Paid | Remaining Balance |\n");
    printf("--------------------------------------------------------------\n");

    for (int i = 1; i <= years * 12; i++) {
        double interestPaid = remainingBalance * monthlyInterestRate;
        double principalPaid = monthlyPayment - interestPaid;
        remainingBalance -= principalPaid;

        // Displaying the details in a formatted manner
        printf("| %-12d | $%-14.2f | $%-13.2f | $%-16.2f |\n", i, principalPaid, interestPaid, remainingBalance);
    }

    printf("--------------------------------------------------------------\n");
    printf("😃 You've successfully completed the journey of your mortgage! 🎉\n");
}