//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

// Function prototypes
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments);
double calculateTotalPayment(double monthlyPayment, int numberOfPayments);
void displayResults(double monthlyPayment, double totalPayment);

int main() {
    double principal; // The amount borrowed
    double annualInterestRate; // Annual interest rate (in percentage)
    int years; // The duration of the loan in years
    
    // Introduction
    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will help you calculate your monthly mortgage payment and total payment over the life of the loan.\n");
    
    // User Input
    printf("Please enter your loan amount (principal): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Enter the duration of the loan (in years): ");
    scanf("%d", &years);
    
    // Convert annual interest rate to monthly and into decimal form
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12; // Total payments
    
    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, numberOfPayments);
    
    // Calculate total payment
    double totalPayment = calculateTotalPayment(monthlyPayment, numberOfPayments);
    
    // Display Results
    displayResults(monthlyPayment, totalPayment);
    
    return 0;
}

// Function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int numberOfPayments) {
    if (monthlyInterestRate == 0) { // Handle zero interest rate case
        return principal / numberOfPayments;
    }
    
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to calculate the total payment over the life of the loan
double calculateTotalPayment(double monthlyPayment, int numberOfPayments) {
    return monthlyPayment * numberOfPayments;
}

// Function to display the results
void displayResults(double monthlyPayment, double totalPayment) {
    printf("\nCalculating results...\n");
    printf("Your monthly mortgage payment is: $%.2f\n", monthlyPayment);
    printf("Total payment over the life of the loan is: $%.2f\n", totalPayment);
}