//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Function to calculate monthly payment */
double calculate_monthly_payment(double principal, double interest_rate, int num_months) {
    double monthly_rate = interest_rate / 100 / 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    return payment;
}

/* Function to calculate total interest paid */
double calculate_total_interest_paid(double principal, double interest_rate, int num_months) {
    double monthly_rate = interest_rate / 100 / 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double total_interest_paid = (payment * num_months) - principal;
    return total_interest_paid;
}

/* Function to calculate amortization schedule */
void calculate_amortization_schedule(double principal, double interest_rate, int num_months) {
    int i;
    double monthly_rate = interest_rate / 100 / 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double balance = principal;

    printf("Amortization Schedule:\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");

    for (i = 1; i <= num_months; i++) {
        double interest = balance * monthly_rate;
        double principal_payment = payment - interest;
        balance -= principal_payment;
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", i, payment, interest, principal_payment, balance);
    }
}

/* Main function */
int main() {
    double principal, interest_rate, num_months;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter number of months: ");
    scanf("%d", &num_months);

    double monthly_payment = calculate_monthly_payment(principal, interest_rate, num_months);
    double total_interest_paid = calculate_total_interest_paid(principal, interest_rate, num_months);

    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total interest paid: $%.2f\n", total_interest_paid);

    calculate_amortization_schedule(principal, interest_rate, num_months);

    return 0;
}