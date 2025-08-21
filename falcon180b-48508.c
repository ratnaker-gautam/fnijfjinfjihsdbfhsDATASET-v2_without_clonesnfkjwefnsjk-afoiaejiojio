//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the monthly payment
double calculate_monthly_payment(double loan_amount, double interest_rate, int number_of_months) {
    double monthly_interest_rate = interest_rate / 1200;
    double denominator = pow(1 + monthly_interest_rate, number_of_months);
    double numerator = (monthly_interest_rate * number_of_months) - 1;
    double monthly_payment = (loan_amount * numerator) / denominator;
    return monthly_payment;
}

// Function to calculate the total interest paid
double calculate_total_interest(double loan_amount, double interest_rate, int number_of_months) {
    double monthly_interest_rate = interest_rate / 1200;
    double denominator = pow(1 + monthly_interest_rate, number_of_months);
    double numerator = (monthly_interest_rate * number_of_months) - 1;
    double total_interest = numerator * loan_amount;
    return total_interest;
}

// Function to calculate the amortization schedule
void calculate_amortization_schedule(double loan_amount, double interest_rate, int number_of_months) {
    double monthly_interest_rate = interest_rate / 1200;
    double denominator = pow(1 + monthly_interest_rate, number_of_months);
    double numerator = (monthly_interest_rate * number_of_months) - 1;
    double monthly_payment = (loan_amount * numerator) / denominator;
    double total_interest = numerator * loan_amount;
    double remaining_balance = loan_amount;

    printf("Amortization Schedule:\n");
    printf("-------------------------\n");
    printf("Month\tPayment\tInterest\tPrincipal\tRemaining Balance\n");
    printf("-------------------------\n");

    for (int i = 1; i <= number_of_months; i++) {
        remaining_balance -= monthly_payment;
        double interest_paid = monthly_payment - (remaining_balance / (number_of_months - i + 1));
        double principal_paid = monthly_payment - interest_paid;
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", i, monthly_payment, interest_paid, principal_paid, remaining_balance);
    }

    printf("Total Interest Paid: $%.2f\n", total_interest);
}

int main() {
    double loan_amount, interest_rate, number_of_months;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("-------------------------------------\n");
    printf("Please enter the loan amount: ");
    scanf("%lf", &loan_amount);
    printf("Please enter the interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Please enter the number of months: ");
    scanf("%d", &number_of_months);

    double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, number_of_months);
    double total_interest = calculate_total_interest(loan_amount, interest_rate, number_of_months);

    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);

    printf("\nAmortization Schedule:\n");
    calculate_amortization_schedule(loan_amount, interest_rate, number_of_months);

    return 0;
}