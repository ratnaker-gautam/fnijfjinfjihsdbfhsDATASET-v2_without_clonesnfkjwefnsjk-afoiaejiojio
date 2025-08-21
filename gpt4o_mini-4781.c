//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: excited
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("****************************************\n");
    printf("🎉 Welcome to the Exciting Mortgage Calculator! 🎉\n");
    printf("****************************************\n");
}

void displayInstructions() {
    printf("\nLet's calculate your monthly mortgage payment!\n");
    printf("You will need to provide:\n");
    printf("1. Loan Amount\n");
    printf("2. Annual Interest Rate (in percentage)\n");
    printf("3. Loan Term (in years)\n");
    printf("Ready? Let's go!\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int loanTermYears) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = loanTermYears * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
    return monthlyPayment;
}

void getInput(double *principal, double *annualInterestRate, int *loanTermYears) {
    printf("Enter the Loan Amount: $");
    scanf("%lf", principal);
    printf("Enter the Annual Interest Rate (in %%): ");
    scanf("%lf", annualInterestRate);
    printf("Enter the Loan Term (in years): ");
    scanf("%d", loanTermYears);
}

void displayResults(double principal, double monthlyPayment, int loanTermYears) {
    printf("\n✨ Result: Your Monthly Mortgage Payment ✨\n");
    printf("-----------------------------------------\n");
    printf("Loan Amount: $%.2lf\n", principal);
    printf("Loan Term: %d years\n", loanTermYears);
    printf("Monthly Payment: $%.2lf\n", monthlyPayment);
}

void endMessage() {
    printf("\nThank you for using the Exciting Mortgage Calculator! 🎉\n");
    printf("Remember: Knowledge is power when it comes to your finances!\n");
    printf("****************************************\n");
}

int main() {
    displayWelcomeMessage();
    displayInstructions();

    double principal;
    double annualInterestRate;
    int loanTermYears;

    getInput(&principal, &annualInterestRate, &loanTermYears);
    
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, loanTermYears);
    
    displayResults(principal, monthlyPayment, loanTermYears);
    endMessage();

    return 0;
}