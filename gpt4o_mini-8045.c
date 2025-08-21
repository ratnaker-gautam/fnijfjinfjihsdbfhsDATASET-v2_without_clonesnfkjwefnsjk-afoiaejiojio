//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define CYBERPUNK_HEADER "=== Neon City Mortgage Calculator ===\n"
#define INPUT_PROMPT "Enter the amount you wish to borrow (in credits): "
#define INTEREST_PROMPT "Enter the interest rate (%): "
#define TERM_PROMPT "Enter the term (in years): "
#define OUTPUT_FORMAT "Your monthly payment is: %.2f credits\n"
#define ESCAPE_KEY 'x'
#define THE_END "=== Thank you for using the Neon City Mortgage Calculator ===\n"

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear screen
}

void welcomeMessage() {
    clearScreen();
    printf("%s", CYBERPUNK_HEADER);
    printf("Welcome to the digital underground of Neon City, where dreams are financed...\n\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
}

void getInput(double *principal, double *annualRate, int *years) {
    printf("%s", INPUT_PROMPT);
    scanf("%lf", principal);
    if (*principal <= 0) {
        printf("Invalid amount. You can't borrow negative or zero credits.\n");
        exit(EXIT_FAILURE);
    }

    printf("%s", INTEREST_PROMPT);
    scanf("%lf", annualRate);
    if (*annualRate <= 0) {
        printf("Invalid interest rate. You can't have negative or zero interest.\n");
        exit(EXIT_FAILURE);
    }

    printf("%s", TERM_PROMPT);
    scanf("%d", years);
    if (*years <= 0) {
        printf("Invalid term. You can't have a negative or zero-term loan.\n");
        exit(EXIT_FAILURE);
    }
}

void displayPaymentPlan(double principal, double monthlyPayment, int years) {
    printf("\n### Payment Plan ###\n");
    printf("Total Loan Amount: %.2f credits\n", principal);
    printf("Monthly Payment: %.2f credits\n", monthlyPayment);
    printf("Total Payments Over %d years: %.2f credits\n", years, monthlyPayment * years * 12);
    printf("Total Interest Paid: %.2f credits\n", (monthlyPayment * years * 12) - principal);
}

void pause() {
    printf("Press '%c' to escape to the Neon City...\n", ESCAPE_KEY);
    while (getchar() != ESCAPE_KEY) {
        // wait for the user to press the escape key
    }
}

int main() {
    double principal, annualRate, monthlyPayment;
    int years;

    welcomeMessage();
    getInput(&principal, &annualRate, &years);
    
    monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    displayPaymentPlan(principal, monthlyPayment, years);
    
    pause();
    printf("%s", THE_END);
    return 0;
}