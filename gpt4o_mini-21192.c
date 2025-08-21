//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgage(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12; // Convert annual rate to monthly and percentage to decimal
    int numberOfPayments = years * 12; // Total number of monthly payments
    double mortgagePayment;

    if (annualRate > 0) {
        mortgagePayment = (principal * monthlyRate) / (1 - pow((1 + monthlyRate), -numberOfPayments));
    } else {
        mortgagePayment = principal / numberOfPayments; // No interest situation
    }

    return mortgagePayment;
}

// Function to get user input with validation
double getValidInput(char* prompt) {
    double value;
    while (1) {
        printf("%s", prompt);
        int res = scanf("%lf", &value);
        if (res == 1 && value > 0) {
            while (getchar() != '\n'); // Clear buffer
            return value;
        } else {
            printf("Invalid input! Please enter a positive number.\n");
            while (getchar() != '\n'); // Clear buffer
        }
    }
}

// Main function
int main() {
    printf("Welcome to the Brave Mortgage Calculator!\n");

    // Getting user input for principal, interest rate, and duration
    double principal = getValidInput("Enter the mortgage principal amount: ");
    double annualRate = getValidInput("Enter the annual interest rate (in percentage): ");
    int years = (int)getValidInput("Enter the number of years for the mortgage: ");

    // Calculate monthly mortgage payment
    double monthlyPayment = calculateMortgage(principal, annualRate, years);

    // Output the results
    printf("\n**************************\n");
    printf("Mortgage Details:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Duration: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    
    // Show total payment and interest paid over the loan period
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    printf("Total Payment Over %d Years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("**************************\n");
    
    // Ask user if they want to calculate another mortgage
    char anotherCalculation;
    printf("Would you like to perform another calculation? (y/n): ");
    while (1) {
        scanf(" %c", &anotherCalculation);
        if (anotherCalculation == 'y' || anotherCalculation == 'Y') {
            main(); // Recursion for another calculation
            break;
        } else if (anotherCalculation == 'n' || anotherCalculation == 'N') {
            printf("Thank you for using the Brave Mortgage Calculator! Goodbye!\n");
            return 0;
        } else {
            printf("Please enter 'y' or 'n': ");
        }
    }

    return 0;
}