//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: romantic
#include <stdio.h>
#include <math.h>

void romanticIntro() {
    printf("🌹 Welcome, dear heart, to the Mortgage Calculator! 🌹\n");
    printf("Here, we shall unfurl the mysteries of your dreams\n");
    printf("And calculate the gentle rhythm of your monthly payments.\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int totalPayments = years * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow((1 + monthlyInterestRate), -totalPayments));
    return monthlyPayment;
}

void romanticFarewell(double monthlyPayment, double principal, double annualInterestRate, int years) {
    printf("\n💖 Your journey begins here with a principal of $%.2f,\n", principal);
    printf("A soft whisper of annual interest at %.2f%%, \n", annualInterestRate);
    printf("For a span of %d years.\n", years);
    printf("Your monthly payment, as lovely as a sonnet, is: $%.2f 💖\n", monthlyPayment);
    printf("Let this calculation guide you in your quest for a cozy hearth.\n");
}

int main() {
    romanticIntro();

    double principal, annualInterestRate;
    int years;

    printf("✨ Please, tell me your desired mortgage amount (principal): $");
    scanf("%lf", &principal);
    
    printf("✨ Whisper the sweet annual interest rate (in %%): ");
    scanf("%lf", &annualInterestRate);
    
    printf("✨ Lastly, share the number of years for this romantic journey: ");
    scanf("%d", &years);

    if (principal < 0 || annualInterestRate < 0 || years <= 0) {
        printf("💔 Oh no, my dear! Please provide positive values for your heart's desires.\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    romanticFarewell(monthlyPayment, principal, annualInterestRate, years);

    printf("\nMay your dreams be as boundless as love itself! 🌌\n");
    return 0;
}