//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: realistic
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n--- Mortgage Calculator Menu ---\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Payment\n");
    printf("3. Calculate Amortization Schedule\n");
    printf("4. Exit\n");
    printf("Select an option (1-4): ");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int months = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -months));
}

double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

void calculateAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double monthlyRate = annualRate / 100 / 12;
    int months = years * 12;
    
    printf("\n--- Amortization Schedule ---\n");
    printf("Month\tPayment\t\tInterest\tPrincipal\tBalance\n");
    
    double remainingBalance = principal;
    
    for(int month = 1; month <= months; month++) {
        double interest = remainingBalance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;
        
        if (remainingBalance < 0) remainingBalance = 0;

        printf("%d\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", 
            month, monthlyPayment, interest, principalPayment, remainingBalance);
    }
}

int main() {
    double principal;
    double annualRate;
    int years;
    int option;

    printf("Welcome to the Mortgage Calculator!\n");
    
    printf("Enter the loan amount (principal): $");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    
    printf("Enter the duration of the loan in years: ");
    scanf("%d", &years);

    do {
        displayMenu();
        scanf("%d", &option);

        switch(option) {
            case 1: {
                double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                printf("\nThe monthly payment is: $%.2f\n", monthlyPayment);
                break;
            }
            case 2: {
                double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
                double totalPayment = calculateTotalPayment(monthlyPayment, years);
                printf("\nThe total payment over the life of the loan is: $%.2f\n", totalPayment);
                break;
            }
            case 3: {
                calculateAmortizationSchedule(principal, annualRate, years);
                break;
            }
            case 4: {
                printf("Exiting the program.\n");
                break;
            }
            default: {
                printf("Invalid option, please choose again.\n");
                break;
            }
        }
    } while(option != 4);

    return 0;
}