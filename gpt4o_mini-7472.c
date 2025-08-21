//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: ephemeral
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("===================================\n");
    printf("      Mortgage Calculator          \n");
    printf("===================================\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Payment\n");
    printf("3. Calculate Total Interest\n");
    printf("4. Exit\n");
    printf("===================================\n");
    printf("Choose an option (1-4): ");
}

float calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12;
    int nPayments = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -nPayments));
}

float calculateTotalPayment(float monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

float calculateTotalInterest(float totalPayment, float principal) {
    return totalPayment - principal;
}

int main() {
    float principal, annualRate;
    int years, choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 4) {
            printf("Exiting Mortgage Calculator. Goodbye!\n");
            break;
        }

        printf("Enter loan principal amount: $");
        scanf("%f", &principal);
        printf("Enter annual interest rate (%%): ");
        scanf("%f", &annualRate);
        printf("Enter loan term in years: ");
        scanf("%d", &years);

        switch (choice) {
            case 1: {
                float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                printf("Monthly Payment: $%.2f\n", monthlyPayment);
                break;
            }
            case 2: {
                float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                float totalPayment = calculateTotalPayment(monthlyPayment, years);
                printf("Total Payment over %d years: $%.2f\n", years, totalPayment);
                break;
            }
            case 3: {
                float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                float totalPayment = calculateTotalPayment(monthlyPayment, years);
                float totalInterest = calculateTotalInterest(totalPayment, principal);
                printf("Total Interest Paid: $%.2f\n", totalInterest);
                break;
            }
            default:
                printf("Invalid choice. Please enter a valid option.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}