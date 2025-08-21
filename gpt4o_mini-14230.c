//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: funny
#include <stdio.h>
#include <math.h>

void slapMyWallet(double amount) {
    printf("Ouch! That stings! You owe me $%.2f!\n", amount);
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;

    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

void welcomeToMortgageMadness() {
    printf("Welcome to the Mortgages R Us!\n");
    printf("Where your dreams of debt simply come true!\n");
    printf("Let’s calculate how much you should cry each month!\n");
}

void enterMortgageDetails(double *principal, double *annualRate, int *years) {
    printf("Enter the amount you wish to borrow (in dollars): ");
    scanf("%lf", principal);
    
    printf("What’s the interest rate (in %%): ");
    scanf("%lf", annualRate);
    
    printf("For how many years do you want to be shackled to this loan?: ");
    scanf("%d", years);
}

void showMortgageDetails(double principal, double monthlyPayment, int years) {
    printf("You borrowed $%.2f for %d years.\n", principal, years);
    printf("Your monthly payment will be a delightful $%.2f!\n", monthlyPayment);
}

void mortgageCalculatorHeadline() {
    printf("\n----------------------------------\n");
    printf("💰 Welcome to the Mortgage Calculator! 💰\n");
    printf("----------------------------------\n\n");
}

void askForRepeat() {
    char choice;
    printf("\nDo you want to play again with your heart? (y/n): ");
    scanf(" %c", &choice);
    
    if (choice == 'y' || choice == 'Y') {
        printf("Back to the drawing board!\n");
    } else {
        printf("Thank you for making me part of your financial misery!\n");
    }
}

int main() {
    double principal, annualRate, monthlyPayment;
    int years;
    char repeat;

    welcomeToMortgageMadness();

    do {
        mortgageCalculatorHeadline();
        enterMortgageDetails(&principal, &annualRate, &years);
        
        monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
        
        showMortgageDetails(principal, monthlyPayment, years);
        slapMyWallet(monthlyPayment * years * 12);
        
        askForRepeat();

    } while (repeat == 'y' || repeat == 'Y');

    printf("Goodbye! May your dreams be free from financial chains!\n");
    return 0;
}