//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: thoughtful
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n-------------------------------------------\n");
    printf("            Mortgage Calculator            \n");
    printf("-------------------------------------------\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total payment over the life of the loan\n");
    printf("3. Escape\n");
    printf("-------------------------------------------\n");
    printf("Please enter your choice: ");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment = (principal * monthlyRate) / (1 - pow((1 + monthlyRate), -totalPayments));
    return monthlyPayment;
}

double calculateTotalPayment(double monthlyPayment, int years) {
    int totalPayments = years * 12;
    return monthlyPayment * totalPayments;
}

void getInput(double *principal, double *annualRate, int *years) {
    printf("Enter loan amount (principal): ");
    scanf("%lf", principal);
    
    printf("Enter annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    
    printf("Enter loan term (in years): ");
    scanf("%d", years);
}

int main() {
    double principal, annualRate, monthlyPayment, totalPayment;
    int years, choice;
    
    printf("Welcome to the Mortgage Calculator!\n");

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getInput(&principal, &annualRate, &years);
                monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                printf("Your monthly payment is: %.2lf\n", monthlyPayment);
                break;
            case 2:
                getInput(&principal, &annualRate, &years);
                monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                totalPayment = calculateTotalPayment(monthlyPayment, years);
                printf("Your total payment over the life of the loan is: %.2lf\n", totalPayment);
                break;
            case 3:
                printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}