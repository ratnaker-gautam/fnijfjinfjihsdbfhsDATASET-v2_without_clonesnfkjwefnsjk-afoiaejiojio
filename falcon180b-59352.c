//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int loanTerm) {
    double monthlyInterestRate = interestRate / 1200;
    double numOfPayments = loanTerm * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numOfPayments));
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double principal, double interestRate, int loanTerm) {
    double numOfPayments = loanTerm * 12;
    double monthlyInterestRate = interestRate / 1200;
    double monthlyPayment = principal * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -numOfPayments));
    double totalInterest = (monthlyPayment * numOfPayments) - principal;
    return totalInterest;
}

int main() {
    double principal, interestRate, loanTerm;
    int choice;

    do {
        printf("\n*** Welcome to the Futuristic Mortgage Calculator ***\n");
        printf("Enter 1 to calculate monthly payment\n");
        printf("Enter 2 to calculate total interest paid\n");
        printf("Enter 3 to exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter the principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the interest rate: ");
                scanf("%lf", &interestRate);
                printf("Enter the loan term (in years): ");
                scanf("%d", &loanTerm);

                double monthlyPayment = calculateMonthlyPayment(principal, interestRate, loanTerm);
                printf("The monthly payment is: $%.2lf\n", monthlyPayment);
                break;

            case 2:
                printf("Enter the principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the interest rate: ");
                scanf("%lf", &interestRate);
                printf("Enter the loan term (in years): ");
                scanf("%d", &loanTerm);

                double totalInterest = calculateTotalInterest(principal, interestRate, loanTerm);
                printf("The total interest paid is: $%.2lf\n", totalInterest);
                break;

            case 3:
                printf("Thank you for using the Futuristic Mortgage Calculator!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice!= 3);

    return 0;
}