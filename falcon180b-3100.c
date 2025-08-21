//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: creative
#include <stdio.h>
#include <math.h>

#define PI 3.14159

//function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double rate, int term) {
    double payment = (principal * rate) / (1 - pow((1 + rate), -term));
    return payment;
}

//function to calculate the total interest paid
double calculateTotalInterest(double principal, double rate, int term) {
    double payment = calculateMonthlyPayment(principal, rate, term);
    double totalInterest = (payment * term) - principal;
    return totalInterest;
}

//function to calculate the amortization schedule
void calculateAmortizationSchedule(double principal, double rate, int term) {
    int numPayments = term * 12;
    double payment = calculateMonthlyPayment(principal, rate, term);
    double balance = principal;
    double interestPaid = 0;
    double principalPaid = 0;

    printf("Amortization Schedule:\n");
    printf("Payment\t\tBalance\tInterest\tPrincipal\n");

    for (int i = 0; i < numPayments; i++) {
        double currentPayment = payment;
        double currentBalance = balance;
        double currentInterest = currentPayment - (currentBalance * rate);
        double currentPrincipal = currentPayment - currentInterest;

        balance -= currentPrincipal;

        printf("$%.2f\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", currentPayment, balance, currentInterest, currentPrincipal);

        interestPaid += currentInterest;
        principalPaid += currentPrincipal;
    }

    printf("\nTotal interest paid: $%.2f\n", interestPaid);
    printf("Total principal paid: $%.2f\n", principalPaid);
}

int main() {
    double principal;
    double rate;
    int term;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &rate);

    printf("Enter the term in years: ");
    scanf("%d", &term);

    double monthlyPayment = calculateMonthlyPayment(principal, rate, term);
    double totalInterest = calculateTotalInterest(principal, rate, term);

    printf("\nMonthly payment: $%.2f\n", monthlyPayment);
    printf("Total interest paid: $%.2f\n", totalInterest);

    calculateAmortizationSchedule(principal, rate, term);

    return 0;
}