//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: excited
#include <stdio.h>
#include <math.h>

void calculateMonthlyPayment(float principal, float annualRate, int years);
void displayMenu();
void getInput(float *principal, float *annualRate, int *years);

int main() {
    float principal = 0.0f;
    float annualRate = 0.0f;
    int years = 0;
    char choice;

    printf("🎉 Welcome to the Exciting Mortgage Calculator! 🎉\n");

    do {
        displayMenu();
        getInput(&principal, &annualRate, &years);
        calculateMonthlyPayment(principal, annualRate, years);
        
        printf("\nWould you like to calculate another mortgage? (y/n): ");
        scanf(" %c", &choice);
        
    } while (choice == 'y' || choice == 'Y');
    
    printf("Thank you for using the Mortgage Calculator! Have a fantastic day! 🌟\n");
    return 0;
}

void displayMenu() {
    printf("\n--- Mortgage Calculator Menu ---\n");
    printf("1. Enter Principal Amount\n");
    printf("2. Enter Annual Interest Rate\n");
    printf("3. Enter Loan Term (Years)\n");
    printf("💡 Please enter your values one by one!\n");
}

void getInput(float *principal, float *annualRate, int *years) {
    printf("Enter the principal amount ($): ");
    scanf("%f", principal);
    
    printf("Enter the annual interest rate (in percentage, e.g., 5 for 5%%): ");
    scanf("%f", annualRate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", years);
}

void calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate;
    int totalPayments;
    
    monthlyRate = (annualRate / 100) / 12; // Convert annual to monthly
    totalPayments = years * 12; // Total number of payments

    // Using formula for monthly payment: M = P[r(1+r)^n] / [(1+r)^n – 1]
    float monthlyPayment = (principal * monthlyRate * pow(1 + monthlyRate, totalPayments)) / 
                           (pow(1 + monthlyRate, totalPayments) - 1);
    
    printf("\n🎊 Your monthly payment is: $%.2f 🎊\n", monthlyPayment);
    
    // Interest and total cost analysis
    float totalCost = monthlyPayment * totalPayments;
    float totalInterest = totalCost - principal;

    printf("💰 Total payment over the life of the loan: $%.2f\n", totalCost);
    printf("💵 Total interest paid over the life of the loan: $%.2f\n", totalInterest);
    printf("🚀 You're one step closer to owning your dream home! 🚀\n");
}