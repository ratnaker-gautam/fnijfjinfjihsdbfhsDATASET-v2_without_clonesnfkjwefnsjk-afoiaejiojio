//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Romeo and Juliet
// Romeo and Juliet Mortgage Calculator

#include <stdio.h>
#include <math.h>

// Constants
#define INTEREST_RATE 0.05
#define LOAN_TERM_MONTHS 360

// Declare Romeo and Juliet's data
struct Romeo {
    double income;
    double downPayment;
    double loanAmount;
    double monthlyPayment;
} romeo;

struct Juliet {
    double income;
    double downPayment;
    double loanAmount;
    double monthlyPayment;
} juliet;

// Function to calculate Romeo's monthly payment
double calculateRomeoMonthlyPayment(struct Romeo romeo) {
    double monthlyInterestRate = INTEREST_RATE / 12;
    double loanTermMonths = LOAN_TERM_MONTHS;
    double monthlyPayment = romeo.loanAmount * monthlyInterestRate * pow((1 + monthlyInterestRate), loanTermMonths) / (pow((1 + monthlyInterestRate), loanTermMonths) - 1);
    return monthlyPayment;
}

// Function to calculate Juliet's monthly payment
double calculateJulietMonthlyPayment(struct Juliet juliet) {
    double monthlyInterestRate = INTEREST_RATE / 12;
    double loanTermMonths = LOAN_TERM_MONTHS;
    double monthlyPayment = juliet.loanAmount * monthlyInterestRate * pow((1 + monthlyInterestRate), loanTermMonths) / (pow((1 + monthlyInterestRate), loanTermMonths) - 1);
    return monthlyPayment;
}

// Function to print Romeo and Juliet's monthly payments
void printMonthlyPayments(struct Romeo romeo, struct Juliet juliet) {
    printf("Romeo's monthly payment: $%.2f\n", romeo.monthlyPayment);
    printf("Juliet's monthly payment: $%.2f\n", juliet.monthlyPayment);
}

// Main function
int main() {
    // Get Romeo's data
    printf("Enter Romeo's income: ");
    scanf("%lf", &romeo.income);
    printf("Enter Romeo's down payment: ");
    scanf("%lf", &romeo.downPayment);
    printf("Enter Romeo's loan amount: ");
    scanf("%lf", &romeo.loanAmount);

    // Get Juliet's data
    printf("Enter Juliet's income: ");
    scanf("%lf", &juliet.income);
    printf("Enter Juliet's down payment: ");
    scanf("%lf", &juliet.downPayment);
    printf("Enter Juliet's loan amount: ");
    scanf("%lf", &juliet.loanAmount);

    // Calculate Romeo and Juliet's monthly payments
    romeo.monthlyPayment = calculateRomeoMonthlyPayment(romeo);
    juliet.monthlyPayment = calculateJulietMonthlyPayment(juliet);

    // Print Romeo and Juliet's monthly payments
    printMonthlyPayments(romeo, juliet);

    return 0;
}