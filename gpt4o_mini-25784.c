//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: irregular
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("Welcome to the Ultimate Mortgage Calculator!\n");
    printf("===========================================\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Total Payment Over Loan Duration\n");
    printf("3. Exit\n");
    printf("Choose an option (1/2/3): ");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    double denominator = pow((1 + monthlyRate), totalPayments) - 1;

    return (principal * monthlyRate * pow((1 + monthlyRate), totalPayments)) / denominator;
}

double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

void calculateMortgage() {
    double principal, annualRate;
    int years;

    printf("Enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", &years);

    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("Your monthly payment will be: %.2lf\n", monthlyPayment);
    
    double totalPayment = calculateTotalPayment(monthlyPayment, years);
    
    printf("Total payment over %d years will be: %.2lf\n", years, totalPayment);
}

int main() {
    int choice;
    
    do {
        displayMenu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                calculateMortgage();
                break;
            case 2:
                printf("Option not available, please calculate monthly payment first!\n");
                break;
            case 3:
                printf("Thank you for using the Ultimate Mortgage Calculator!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 3);

    return 0;
}