//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: funny
#include <stdio.h>
#include <math.h>

#define MAX_YEARS 30
#define MAX_AMOUNT 1000000
#define MONTHS_IN_A_YEAR 12
#define MAX_INTEREST_RATE 15

void greetUser() {
    printf("Welcome to the Mortgage Madness Calculator!\n");
    printf("We promise we won't leave you penniless... mostly!\n");
}

double getValidInput(const char* prompt, double min, double max) {
    double value;
    while (1) {
        printf("%s (%.2f - %.2f): ", prompt, min, max);
        if(scanf("%lf", &value) != 1 || value < min || value > max) {
            printf("Oops! Looks like that input is a little too ambitious!\n");
            while(getchar() != '\n'); // Clear the buffer
        } else {
            break;
        }
    }
    return value;
}

double calculateMonthlyPayment(double loanAmount, double annualInterestRate, int loanTermYears) {
    double monthlyRate = annualInterestRate / 100 / MONTHS_IN_A_YEAR;
    int totalPayments = loanTermYears * MONTHS_IN_A_YEAR;

    double numerator = loanAmount * monthlyRate * pow(1 + monthlyRate, totalPayments);
    double denominator = pow(1 + monthlyRate, totalPayments) - 1;

    return numerator / denominator;
}

void displayMortgageDetails(double loanAmount, double monthlyPayment, double totalPayment, double totalInterest) {
    printf("Here are the mortgage details, hold onto your hats!\n");
    printf("Loan Amount: $%.2f\n", loanAmount);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over the term: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n\n", totalInterest);
    printf("Congratulations! You've officially signed up for decades of financial joy!\n");
}

void showHelp() {
    printf("Need help? Here are some tips:\n");
    printf("1. The interest rate is like that friend who always wants to borrow money.\n");
    printf("2. A 30-year mortgage means your house will be paid off when you're eligible for Social Security!\n");
    printf("3. Don't forget to factor in taxes, insurance, and your sanity when budgeting!\n");
}

int main() {
    // Start the silliness!
    greetUser();
    
    double loanAmount = getValidInput("Enter your desired mortgage amount", 1, MAX_AMOUNT);
    double annualInterestRate = getValidInput("Enter your annual interest rate", 0.1, MAX_INTEREST_RATE);
    int loanTermYears = getValidInput("Enter the loan term in years", 1, MAX_YEARS);
    
    double monthlyPayment = calculateMonthlyPayment(loanAmount, annualInterestRate, loanTermYears);
    double totalPayment = monthlyPayment * loanTermYears * MONTHS_IN_A_YEAR;
    double totalInterest = totalPayment - loanAmount;

    displayMortgageDetails(loanAmount, monthlyPayment, totalPayment, totalInterest);
    showHelp();

    printf("Thank you for using the Mortgage Madness Calculator! May your financial decisions be ever in your favor!\n");
    
    return 0;
}