//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: energetic
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12; // Convert annual to monthly
    int numberOfPayments = years * 12; // Total number of payments
    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to print the payment schedule
void printPaymentSchedule(double principal, double monthlyPayment, double annualInterestRate, int years) {
    printf("\n\n--- Your Amortization Schedule ---\n");
    printf("   Month   |   Principal   |   Interest   |   Balance   \n");
    printf("----------------------------------------------------------\n");

    double balance = principal;
    double monthlyInterestRate = annualInterestRate / 100 / 12;

    for (int month = 1; month <= years * 12; month++) {
        double interestPayment = balance * monthlyInterestRate; // Interest for this period
        double principalPayment = monthlyPayment - interestPayment; // Principal paid this period
        balance -= principalPayment; // Reduce balance

        printf("   %3d    |   %9.2f   |   %9.2f   |   %9.2f   \n", 
               month, principalPayment, interestPayment, balance);

        if (balance < 0) break; // In case it overpays
    }
}

// Main function
int main() {
    printf("Welcome to the Energetic Mortgage Calculator!\n");
    printf("------------------------------------------------\n");

    double principal;
    double annualInterestRate;
    int years;

    // Getting user input
    printf("Enter the principal amount (e.g., 300000): ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (e.g., 3.75): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the number of years (e.g., 30): ");
    scanf("%d", &years);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years); 

    // Output the payment details
    printf("\nAwesome! Here are your mortgage details:\n");
    printf("------------------------------------------------\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    
    // Print amortization schedule
    printPaymentSchedule(principal, monthlyPayment, annualInterestRate, years);

    printf("------------------------------------------------\n");
    printf("Thank you for using the Energetic Mortgage Calculator!\n");
    printf("May your financial journey be thrilling and prosperous!\n");

    return 0;
}