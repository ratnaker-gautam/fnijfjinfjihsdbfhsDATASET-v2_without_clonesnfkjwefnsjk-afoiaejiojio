//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: inquisitive
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("Welcome to the Curious Mortgage Calculator!\n");
    printf("Have you ever wondered how much your monthly mortgage payments would be?\n");
    printf("Let's find out together!\n\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;

    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    return monthlyPayment;
}

void collectUserInput(double *principal, double *annualRate, int *years) {
    printf("First, tell me the total amount you want to borrow (principal): ");
    scanf("%lf", principal);
    
    printf("Next, what is the annual interest rate you're considering (in percentage)? ");
    scanf("%lf", annualRate);
    
    printf("Finally, how many years do you plan to pay off this loan? ");
    scanf("%d", years);
}

void displayResult(double monthlyPayment) {
    printf("\nYour calculated monthly payment comes out to be: $%.2f\n", monthlyPayment);
    printf("Isn't it fascinating how a little bit of math can help you plan your future finances?\n\n");
}

void askFutureQuestions() {
    char response;
    printf("Would you like to explore more about the impacts of making extra payments? (y/n): ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        printf("\nSudden thoughts?! Let me enlighten you with some numbers!\n");
    } else {
        printf("\nThat's alright, understanding your payments is already a great step!\n");
    }
}

void extraPaymentCalculator(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double additionalPayment;

    printf("How much would you like to pay extra each month? ");
    scanf("%lf", &additionalPayment);

    double newMonthlyPayment = monthlyPayment + additionalPayment;
    int newTotalPayments = -(log(1 - (principal * (annualRate / 100 / 12) / newMonthlyPayment)) / log(1 + (annualRate / 100 / 12)));
    int originalTotalPayments = years * 12;

    printf("\nWith an additional payment of $%.2f per month,\n", additionalPayment);
    printf("Your new monthly payment is: $%.2f\n", newMonthlyPayment);
    printf("You will pay off your mortgage in approximately: %d months (or %.2f years)\n", newTotalPayments, newTotalPayments / 12.0);

    // Calculate interest saved
    double totalInterestSaved = (originalTotalPayments * monthlyPayment) - (newTotalPayments * newMonthlyPayment);
    printf("You will save about: $%.2f in interest!\n\n", totalInterestSaved);
}

int main() {
    double principal = 0.0;
    double annualRate = 0.0;
    int years = 0;

    displayWelcomeMessage();
    
    collectUserInput(&principal, &annualRate, &years);
    
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    displayResult(monthlyPayment);
    
    askFutureQuestions();
    
    // If user wants to know more about extra payments
    char response;
    printf("Would you like to perform an extra payment analysis? (y/n): ");
    scanf(" %c", &response);
    
    if (response == 'y' || response == 'Y') {
        extraPaymentCalculator(principal, annualRate, years);
    } else {
        printf("Thank you for using the Curious Mortgage Calculator! Have a great day!\n");
    }

    return 0;
}