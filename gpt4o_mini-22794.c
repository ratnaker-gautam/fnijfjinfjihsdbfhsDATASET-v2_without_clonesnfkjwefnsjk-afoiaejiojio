//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>

void displayIntro() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("A Mortgage Calculator shall grace the screen.\n\n");
    printf("Enter thy mortgage sum, the interest, and the years,\n");
    printf("And we'll find thy monthly dues through hopes and fears.\n\n");
}

double calculateMonthlyPayment(double principal, double interestRate, int years) {
    double monthlyRate = interestRate / 100 / 12;
    int numPayments = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numPayments));
}

void displayResults(double monthlyPayment, double totalPayment, double interestPaid) {
    printf("Oh, loyal friend, behold the numbers bright:\n");
    printf("Thy monthly payment shall be: $%.2f\n", monthlyPayment);
    printf("Total payment, with interest cast, dost be: $%.2f\n", totalPayment);
    printf("The interest thou payest over time, $%.2f, doth be in sight.\n\n", interestPaid);
}

void farewell() {
    printf("Parting is such sweet sorrow, thus we must say,\n");
    printf("May thy financial journey be bright as the day.\n");
}

int main() {
    double principal, interestRate;
    int years;

    displayIntro();

    printf("Enter the principal (loan amount) in dollars: ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter the term of the loan in years: ");
    scanf("%d", &years);
    
    if (principal <= 0 || interestRate < 0 || years <= 0) {
        printf("Alas! Input values must be positive. Try again.\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, years);
    double totalPayment = monthlyPayment * years * 12;
    double interestPaid = totalPayment - principal;

    displayResults(monthlyPayment, totalPayment, interestPaid);
    
    farewell();

    return 0;
}