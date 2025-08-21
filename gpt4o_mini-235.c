//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12;
    
    // Calculate monthly payment using the formula
    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    
    return monthlyPayment;
}

// Function to display the amortization schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12;
    
    printf("\nAmortization Schedule:\n");
    printf("--------------------------------------------------\n");
    printf("| Payment No | Principal Payment | Interest Payment | Total Payment |\n");
    printf("--------------------------------------------------\n");

    double remainingBalance = principal;

    for (int paymentNumber = 1; paymentNumber <= numberOfPayments; paymentNumber++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        // Formatting output for readability
        printf("| %-11d | $%-17.2f | $%-15.2f | $%-12.2f |\n", 
               paymentNumber, principalPayment, interestPayment, monthlyPayment);
    }

    printf("--------------------------------------------------\n");
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    // Get user input
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: $");
    scanf("%lf", &principal);
    printf("Please enter the annual interest rate (in %%): ");
    scanf("%lf", &annualInterestRate);
    printf("Please enter the number of years for the mortgage: ");
    scanf("%d", &years);

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    // Display results
    printf("\nYour monthly mortgage payment is: $%.2f\n", monthlyPayment);
    
    // Display amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, years);

    return 0;
}