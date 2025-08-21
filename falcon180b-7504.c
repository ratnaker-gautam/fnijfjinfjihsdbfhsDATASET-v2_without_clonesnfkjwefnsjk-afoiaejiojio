//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>

/* Function prototypes */
double calculateMonthlyPayment(double loanAmount, double interestRate, int term);
double calculateTotalInterest(double loanAmount, double interestRate, int term);
double calculateTotalCost(double loanAmount, double interestRate, int term);

int main() {
    double loanAmount, interestRate, term;
    int choice;

    printf("Enter loan amount: ");
    scanf("%lf", &loanAmount);

    printf("Enter interest rate (in decimal form): ");
    scanf("%lf", &interestRate);

    printf("Enter mortgage term (in years): ");
    scanf("%d", &term);

    printf("\nSelect an option:\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total interest\n");
    printf("3. Calculate total cost\n");
    printf("4. Exit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("\nMonthly Payment: $%.2lf\n", calculateMonthlyPayment(loanAmount, interestRate, term));
            break;
        case 2:
            printf("\nTotal Interest: $%.2lf\n", calculateTotalInterest(loanAmount, interestRate, term));
            break;
        case 3:
            printf("\nTotal Cost: $%.2lf\n", calculateTotalCost(loanAmount, interestRate, term));
            break;
        case 4:
            printf("\nExiting program...\n");
            break;
        default:
            printf("\nInvalid option selected!\n");
    }

    return 0;
}

double calculateMonthlyPayment(double loanAmount, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 1200;
    double monthlyPayment = (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -term * 12));

    return round(monthlyPayment * 100) / 100;
}

double calculateTotalInterest(double loanAmount, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 1200;
    double monthlyPayment = (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -term * 12));
    double totalInterest = (monthlyPayment * term * 12) - loanAmount;

    return round(totalInterest * 100) / 100;
}

double calculateTotalCost(double loanAmount, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 1200;
    double monthlyPayment = (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -term * 12));
    double totalInterest = (monthlyPayment * term * 12) - loanAmount;
    double totalCost = loanAmount + totalInterest;

    return round(totalCost * 100) / 100;
}