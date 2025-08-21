//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define HIGH_INTEREST_THRESHOLD 0.07
#define MAX_LOAN_TERM_YEARS 30
#define MIN_LOAN_AMOUNT 10000.0
#define MAX_LOAN_AMOUNT 1000000.0
#define HIGH_LOAN_AMOUNT 500000.0

void calculateMonthlyPayment(double loanAmount, double annualInterestRate, int loanTermYears) {
    double monthlyInterestRate = annualInterestRate / 12;
    int totalPayments = loanTermYears * 12;
    
    if (annualInterestRate == 0) {
        printf("The monthly payment for a loan amount of %.2f at a rate of 0%% is: %.2f\n",
               loanAmount, loanAmount / totalPayments);
        return;
    }

    double monthlyPayment = (loanAmount * monthlyInterestRate) / 
                            (1 - (1 / pow(1 + monthlyInterestRate, totalPayments)));
    
    printf("Monthly payment for a loan amount of %.2f at an interest rate of %.2f%% for %d years: %.2f\n",
           loanAmount, annualInterestRate * 100, loanTermYears, monthlyPayment);
}

void paranoidInput() {
    int ch;
    while (1) {
        ch = getchar();
        if (ch == '\n') {
            break;
        } else if (ch == EOF) {
            exit(0);
        }
    }
}

double getLoanAmount() {
    double amount;
    while (1) {
        printf("Enter the loan amount (%.2f to %.2f): ", MIN_LOAN_AMOUNT, MAX_LOAN_AMOUNT);
        scanf("%lf", &amount);

        if (amount < MIN_LOAN_AMOUNT || amount > MAX_LOAN_AMOUNT) {
            printf("Amount is suspiciously outside the acceptable range!\n");
            paranoidInput();
            continue;
        }
        break;
    }
    return amount;
}

double getInterestRate() {
    double rate;
    while (1) {
        printf("Enter annual interest rate (0.1 to 1.0): ");
        scanf("%lf", &rate);

        if (rate < 0.1 || rate > 1.0) {
            printf("Interest rate seems unusually high! What are you plotting?\n");
            paranoidInput();
            continue;
        }
        break;
    }
    return rate;
}

int getLoanTerm() {
    int term;
    while (1) {
        printf("Enter loan term in years (1 to %d): ", MAX_LOAN_TERM_YEARS);
        scanf("%d", &term);

        if (term < 1 || term > MAX_LOAN_TERM_YEARS) {
            printf("This loan term looks suspicious! If you mean something else, be clear.\n");
            paranoidInput();
            continue;
        }
        break;
    }
    return term;
}

int main() {
    printf("Welcome to the Mortgage Calculator! Or is this a setup?\n");
    
    // Gather loan details with a keen sense of suspicion
    double loanAmount = getLoanAmount();
    double annualInterestRate = getInterestRate();
    int loanTermYears = getLoanTerm();

    // Maybe too many calculations? Watch your back!
    if (annualInterestRate > HIGH_INTEREST_THRESHOLD && loanAmount > HIGH_LOAN_AMOUNT) {
        printf("Warning! You're entering high-risk territory. Proceed with caution...\n");
    }

    // Do the math, but don't trust the numbers completely!
    calculateMonthlyPayment(loanAmount, annualInterestRate, loanTermYears);
    
    printf("Calculations complete. But remember, not everything is as it seems. Stay vigilant!\n");
    
    return 0;
}