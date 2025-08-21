//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: innovative
#include <stdio.h>
#include <math.h>

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear the screen
}

void displayHeader() {
    printf("==============================================\n");
    printf("          WELCOME TO MORTGAGE CALCULATOR\n");
    printf("==============================================\n");
}

void promptUser(float* principal, float* rate, int* years) {
    printf("Enter principal loan amount (e.g., 300000): ");
    scanf("%f", principal);

    printf("Enter annual interest rate (in percentage, e.g., 5.5): ");
    scanf("%f", rate);

    printf("Enter number of years for the loan (e.g., 30): ");
    scanf("%d", years);
}

float calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12; // Convert annual rate percent to a monthly decimal
    int totalPayments = years * 12; // Total number of monthly payments

    // Monthly payment formula
    float payment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    return payment;
}

void displayResults(float principal, float rate, int years, float monthlyPayment) {
    float totalPayment = monthlyPayment * years * 12;
    float totalInterest = totalPayment - principal;

    printf("==============================================\n");
    printf("           MORTGAGE PAYMENT SUMMARY\n");
    printf("==============================================\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", rate);
    printf("Loan Duration: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment Over Loan Duration: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("==============================================\n");
}

int main() {
    float principal, rate;
    int years;
    char continueCalc;

    do {
        clearScreen(); // Clear the screen before each calculation
        displayHeader(); // Display header for clarity

        promptUser(&principal, &rate, &years); // Get user input

        // Calculate monthly payment
        float monthlyPayment = calculateMonthlyPayment(principal, rate, years);

        // Display result
        displayResults(principal, rate, years, monthlyPayment);

        printf("Would you like to perform another calculation? (y/n): ");
        scanf(" %c", &continueCalc); // Notice the space before %c to capture any newline characters

    } while (continueCalc == 'y' || continueCalc == 'Y');

    printf("Thank you for using the Mortgage Calculator! Goodbye.\n");
    return 0;
}