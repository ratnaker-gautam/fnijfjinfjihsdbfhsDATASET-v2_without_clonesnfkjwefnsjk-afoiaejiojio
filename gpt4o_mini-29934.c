//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <math.h>

// Function to calculate the monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double payment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return payment;
}

// Function to display the amortization schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    double balance = principal;
    double monthlyInterestRate = annualInterestRate / 100 / 12;

    printf("\nAmortization Schedule:\n");
    printf("Payment#\tPayment\t\tPrincipal\tInterest\tBalance\n");
    
    for (int paymentNumber = 1; paymentNumber <= numberOfPayments; paymentNumber++) {
        double interest = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;
        
        printf("%3d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n",
               paymentNumber,
               monthlyPayment,
               principalPayment,
               interest,
               balance > 0 ? balance : 0.0); // Ensure balance doesn't go negative
    }
}

// Function to read user input
void readUserInput(double *principal, double *annualInterestRate, int *years) {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount: $");
    scanf("%lf", principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Please enter the number of years for the loan: ");
    scanf("%d", years);
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    // Read input from the user
    readUserInput(&principal, &annualInterestRate, &years);
    
    int numberOfPayments = years * 12; // Total number of monthly payments

    // Calculate and display the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    printf("\nYour Monthly Mortgage Payment will be: $%.2f\n", monthlyPayment);
    
    // Display the amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, numberOfPayments);

    printf("\nThank you for using the Mortgage Calculator! Happy to help you with your home financing needs.\n");

    return 0;
}