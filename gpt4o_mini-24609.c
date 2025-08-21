//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <math.h>

#define MAX_YEARS 30
#define MAX_RATE 30.0
#define MAX_LOAN 1000000.0

void showIntro() {
    printf("\n==== Welcome to the Mortgage Calculator ====\n");
    printf("This program will help you calculate your monthly mortgage payment.\n");
}

double getLoanAmount() {
    double loan;
    printf("\nEnter the loan amount (up to %.2f): ", MAX_LOAN);
    scanf("%lf", &loan);

    while (loan < 0 || loan > MAX_LOAN) {
        printf("Invalid amount. Please enter a loan amount between 0 and %.2f: ", MAX_LOAN);
        scanf("%lf", &loan);
    }
    return loan;
}

double getInterestRate() {
    double rate;
    printf("Enter the annual interest rate (in percentage, up to %.2f): ", MAX_RATE);
    scanf("%lf", &rate);

    while (rate < 0 || rate > MAX_RATE) {
        printf("Invalid rate. Please enter an interest rate between 0 and %.2f: ", MAX_RATE);
        scanf("%lf", &rate);
    }
    return rate / 100;  // Convert to decimal
}

int getLoanTerm() {
    int years;
    printf("Enter the loan term (in years, up to %d): ", MAX_YEARS);
    scanf("%d", &years);

    while (years <= 0 || years > MAX_YEARS) {
        printf("Invalid term. Please enter a loan term between 1 and %d: ", MAX_YEARS);
        scanf("%d", &years);
    }
    return years;
}

double calculateMonthlyPayment(double loan, double monthlyRate, int termMonths) {
    if (monthlyRate == 0) {
        return loan / termMonths;
    }
    return loan * (monthlyRate * pow(1 + monthlyRate, termMonths)) / (pow(1 + monthlyRate, termMonths) - 1);
}

void displayResults(double loan, double rate, int term, double payment) {
    printf("\n==== Mortgage Summary ====\n");
    printf("Loan Amount: $%.2f\n", loan);
    printf("Annual Interest Rate: %.2f%%\n", rate * 100);
    printf("Loan Term: %d years\n", term);
    printf("Monthly Payment: $%.2f\n", payment);
}

int main() {
    showIntro();

    double loan = getLoanAmount();
    double annualRate = getInterestRate();
    int termYears = getLoanTerm();
    double monthlyRate = annualRate / 12;
    int termMonths = termYears * 12;

    double monthlyPayment = calculateMonthlyPayment(loan, monthlyRate, termMonths);
    displayResults(loan, annualRate, termYears, monthlyPayment);

    printf("\nThank you for using the Mortgage Calculator. Press Enter to exit...");
    getchar();  // Consume newline character left by scanf
    getchar();  // Wait for user to press Enter

    return 0;
}