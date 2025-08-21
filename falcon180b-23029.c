//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculate_monthly_payment(double loan_amount, double interest_rate, int number_of_months) {
    double monthly_interest_rate = interest_rate / 1200;
    double monthly_payment = (loan_amount * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_months));
    return monthly_payment;
}

// Function to calculate total interest paid
double calculate_total_interest_paid(double loan_amount, double interest_rate, int number_of_months) {
    double monthly_interest_rate = interest_rate / 1200;
    double monthly_payment = (loan_amount * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_months));
    double total_interest_paid = (monthly_payment * number_of_months) - loan_amount;
    return total_interest_paid;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double loan_amount, double interest_rate, int number_of_months) {
    double monthly_interest_rate = interest_rate / 1200;
    double monthly_payment = (loan_amount * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_months));
    double total_interest_paid = (monthly_payment * number_of_months) - loan_amount;
    double remaining_principal = loan_amount;

    printf("Amortization Schedule:\n");
    printf("Month\tPayment\tPrincipal\tInterest\tRemaining Principal\n");

    for (int i = 1; i <= number_of_months; i++) {
        double principal_payment = monthly_payment - (monthly_payment - remaining_principal * monthly_interest_rate);
        remaining_principal -= principal_payment;
        double interest_payment = monthly_payment - principal_payment;

        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", i, monthly_payment, principal_payment, interest_payment, remaining_principal);
    }

    printf("\nTotal Interest Paid: %.2f\n", total_interest_paid);
}

int main() {
    double loan_amount, interest_rate, number_of_months;

    printf("Enter loan amount: ");
    scanf("%lf", &loan_amount);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter number of months: ");
    scanf("%d", &number_of_months);

    double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, number_of_months);
    double total_interest_paid = calculate_total_interest_paid(loan_amount, interest_rate, number_of_months);

    printf("\nMonthly Payment: %.2f\n", monthly_payment);
    printf("Total Interest Paid: %.2f\n", total_interest_paid);
    calculate_amortization_schedule(loan_amount, interest_rate, number_of_months);

    return 0;
}