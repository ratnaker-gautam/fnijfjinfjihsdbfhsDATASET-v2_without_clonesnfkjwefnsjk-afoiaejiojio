//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: cheerful
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;

    // Using the formula for monthly payment calculation
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    
    return monthlyPayment;
}

// Function to display the mortgage summary
void displaySummary(double principal, double annualRate, int years, double monthlyPayment) {
    printf("\n🎉🎉 Mortgage Summary 🎉🎉\n");
    printf("----------------------------------\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("----------------------------------\n");
    printf("Your Monthly Payment will be: $%.2f\n", monthlyPayment);
    printf("🎊 Congratulations! You are ready to buy your dream home! 🎊\n");
}

int main() {
    double principal, annualRate;
    int years;

    printf("💰 Welcome to the Joyful Mortgage Calculator! 💰\n");
    printf("Please enter the mortgage principal amount (e.g., 300000): $");
    scanf("%lf", &principal);

    printf("Please enter the annual interest rate (e.g., 3.5): ");
    scanf("%lf", &annualRate);

    printf("Please enter the number of years for the mortgage (e.g., 30): ");
    scanf("%d", &years);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);

    // Display the mortgage summary
    displaySummary(principal, annualRate, years, monthlyPayment);
    
    printf("\nThank you for using the Joyful Mortgage Calculator! Have a wonderful day! ☀️\n");
    
    return 0;
}