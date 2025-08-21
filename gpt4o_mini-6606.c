//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: random
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n=== Welcome to the Mortgage Calculator ===\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total payment\n");
    printf("3. Calculate interest paid\n");
    printf("4. Exit\n");
    printf("===========================================\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int months = years * 12;
    double monthlyPayment;
    
    if (annualRate == 0) {
        monthlyPayment = principal / months;
    } else {
        monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -months));
    }
    
    return monthlyPayment;
}

double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

double calculateInterestPaid(double totalPayment, double principal) {
    return totalPayment - principal;
}

void getInput(double *principal, double *annualRate, int *years) {
    printf("Enter the principal amount (loan): $");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    
    printf("Enter the number of years: ");
    scanf("%d", years);
}

int main() {
    int choice;
    double principal, annualRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 4) {
            printf("Thank you for using the mortgage calculator!\n");
            break;
        }

        getInput(&principal, &annualRate, &years);

        switch (choice) {
            case 1: {
                double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                printf("Your monthly payment is: $%.2lf\n", monthlyPayment);
                break;
            }
            case 2: {
                double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                double totalPayment = calculateTotalPayment(monthlyPayment, years);
                printf("Your total payment over %d years is: $%.2lf\n", years, totalPayment);
                break;
            }
            case 3: {
                double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                double totalPayment = calculateTotalPayment(monthlyPayment, years);
                double interestPaid = calculateInterestPaid(totalPayment, principal);
                printf("Total interest paid over %d years: $%.2lf\n", years, interestPaid);
                break;
            }
            default:
                printf("Invalid choice. Please select again.\n");
                break;
        }
    }

    return 0;
}