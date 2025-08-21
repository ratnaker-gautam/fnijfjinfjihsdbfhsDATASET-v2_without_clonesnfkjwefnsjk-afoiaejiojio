//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: shocked
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12; // Convert annual rate to monthly and percentage to decimal
    int numberOfPayments = years * 12; // Total number of payments
    double denominator = pow((1 + monthlyRate), numberOfPayments) - 1;

    if (denominator == 0) // Edge case to avoid division by zero
        return 0;

    double monthlyPayment = (principal * monthlyRate * pow((1 + monthlyRate), numberOfPayments)) / denominator;
    return monthlyPayment;
}

// Function to calculate total interest paid over the life of the loan
double calculateTotalInterest(double monthlyPayment, int years, double principal) {
    int numberOfPayments = years * 12;
    double totalPaid = monthlyPayment * numberOfPayments;
    double totalInterest = totalPaid - principal;
    return totalInterest;
}

int main() {
    double principal;
    double annualRate;
    int years;

    printf("🔍 **MORTGAGE CALCULATOR** 🔍\n");
    printf("Are you ready? Let’s calculate your mortgage!\n");

    // Input for principal
    printf("Enter loan amount (Principal): $");
    if (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("😱 Invalid principal amount! Please restart the program.\n");
        return 1;
    }

    // Input for annual interest rate
    printf("Enter annual interest rate (in percentage): ");
    if (scanf("%lf", &annualRate) != 1 || annualRate <= 0) {
        printf("😱 Invalid interest rate! Please restart the program.\n");
        return 1;
    }

    // Input for loan term in years
    printf("Enter loan term (in years): ");
    if (scanf("%d", &years) != 1 || years <= 0) {
        printf("😱 Invalid loan term! Please restart the program.\n");
        return 1;
    }
    
    printf("🥳 Calculating your mortgage... Please wait...\n\n");

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    // Calculate the total interest paid
    double totalInterest = calculateTotalInterest(monthlyPayment, years, principal);
    
    // Output results
    printf("🔑 **MORTGAGE SUMMARY** 🔑\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("😱 Monthly Payment: $%.2f\n", monthlyPayment);
    printf("💰 Total Interest Paid: $%.2f\n\n", totalInterest);
    
    printf("🚀 Thank you for using the Mortgage Calculator! 💼\n");
    return 0;
}