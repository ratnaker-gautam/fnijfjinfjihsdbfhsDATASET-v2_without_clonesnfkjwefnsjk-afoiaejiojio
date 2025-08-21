//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("=== Mortgage Calculator ===\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Payment\n");
    printf("3. Calculate Total Interest\n");
    printf("4. Exit\n");
    printf("===========================\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

double calculateTotalPayment(double monthlyPayment, int years) {
    int numberOfPayments = years * 12;
    double totalPayment = monthlyPayment * numberOfPayments;
    return totalPayment;
}

double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

void calculateMortgage() {
    double principal, annualRate;
    int years;

    printf("Enter Loan Amount (Principal): ");
    scanf("%lf", &principal);
    printf("Enter Annual Interest Rate (in percentage): ");
    scanf("%lf", &annualRate);
    printf("Enter Duration of Loan (in years): ");
    scanf("%d", &years);
    
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double totalPayment = calculateTotalPayment(monthlyPayment, years);
    double totalInterest = calculateTotalInterest(totalPayment, principal);
    
    printf("\n--- Mortgage Breakdown ---\n");
    printf("Monthly Payment: %.2f\n", monthlyPayment);
    printf("Total Payment over %d years: %.2f\n", years, totalPayment);
    printf("Total Interest Paid: %.2f\n", totalInterest);
    printf("--------------------------\n");
}

int main() {
    int choice;

    do {
        displayMenu();
        printf("Select an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
            case 2:
            case 3:
                calculateMortgage();
                break;
            case 4:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }

    } while (choice != 4);

    return 0;
}