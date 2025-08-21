//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    double denominator = pow(1 + monthlyRate, numberOfPayments) - 1;
    return (principal * monthlyRate * pow(1 + monthlyRate, numberOfPayments)) / denominator;
}

// Function to calculate the total payment
double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

// Function to calculate total interest
double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

// Main function
int main() {
    double principal;
    double annualRate;
    int years;

    // Let's get user input
    printf("Welcome to the C Mortgage Calculator!\n");
    
    printf("Enter the loan amount (principal): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", &annualRate);

    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    // Calculate total payment and total interest
    double totalPayment = calculateTotalPayment(monthlyPayment, years);
    double totalInterest = calculateTotalInterest(totalPayment, principal);
    
    // Display results
    printf("\n--- Mortgage Summary ---\n");
    printf("Loan amount (principal): $%.2f\n", principal);
    printf("Annual interest rate: %.2f%%\n", annualRate);
    printf("Loan term: %d years\n", years);
    printf("Monthly payment: $%.2f\n", monthlyPayment);
    printf("Total payment over the term: $%.2f\n", totalPayment);
    printf("Total interest paid: $%.2f\n", totalInterest);

    // Ask if the user wants to calculate again
    char choice;
    printf("\nDo you want to calculate another mortgage? (y/n): ");
    scanf(" %c", &choice);
    
    while (choice == 'y' || choice == 'Y') {
        printf("\nEnter the loan amount (principal): ");
        scanf("%lf", &principal);
        
        printf("Enter the annual interest rate (in percent): ");
        scanf("%lf", &annualRate);
        
        printf("Enter the number of years for the loan: ");
        scanf("%d", &years);
        
        monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
        totalPayment = calculateTotalPayment(monthlyPayment, years);
        totalInterest = calculateTotalInterest(totalPayment, principal);
        
        printf("\n--- Mortgage Summary ---\n");
        printf("Loan amount (principal): $%.2f\n", principal);
        printf("Annual interest rate: %.2f%%\n", annualRate);
        printf("Loan term: %d years\n", years);
        printf("Monthly payment: $%.2f\n", monthlyPayment);
        printf("Total payment over the term: $%.2f\n", totalPayment);
        printf("Total interest paid: $%.2f\n", totalInterest);

        printf("\nDo you want to calculate another mortgage? (y/n): ");
        scanf(" %c", &choice);
    }

    printf("Thank you for using the C Mortgage Calculator! Goodbye!\n");
    return 0;
}