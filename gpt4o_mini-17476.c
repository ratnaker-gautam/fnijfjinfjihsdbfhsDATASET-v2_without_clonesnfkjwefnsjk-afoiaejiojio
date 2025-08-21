//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>

void displayMenu();
double calculateMonthlyPayment(double principal, double annualInterestRate, int years);
void clearInputBuffer();

int main() {
    double principal;
    double annualInterestRate;
    int years;

    while (1) {
        displayMenu();
        
        printf("Enter the principal loan amount: ");
        if (scanf("%lf", &principal) != 1 || principal <= 0) {
            printf("Invalid input. Please enter a positive number.\n");
            clearInputBuffer();
            continue;
        }

        printf("Enter annual interest rate (in percentage): ");
        if (scanf("%lf", &annualInterestRate) != 1 || annualInterestRate < 0) {
            printf("Invalid input. Please enter a non-negative percentage.\n");
            clearInputBuffer();
            continue;
        }

        printf("Enter the term of the loan in years: ");
        if (scanf("%d", &years) != 1 || years <= 0) {
            printf("Invalid input. Please enter a positive integer.\n");
            clearInputBuffer();
            continue;
        }

        double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
        printf("Your monthly payment will be: %.2lf\n\n", monthlyPayment);

        char choice;
        printf("Do you want to calculate another mortgage? (y/n): ");
        clearInputBuffer();  // Clear the buffer before reading the character input
        choice = getchar();
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }

    printf("Exiting the program. Thank you!\n");
    return 0;
}

void displayMenu() {
    printf("------------- Mortgage Calculator -------------\n");
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please provide the following details.\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int totalPayments = years * 12;
    
    if (monthlyInterestRate == 0) {
        return principal / totalPayments; // Simple division if zero interest
    }

    double monthlyPayment = principal * (monthlyInterestRate * pow(1 + monthlyInterestRate, totalPayments)) / 
                            (pow(1 + monthlyInterestRate, totalPayments) - 1);
    return monthlyPayment;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}