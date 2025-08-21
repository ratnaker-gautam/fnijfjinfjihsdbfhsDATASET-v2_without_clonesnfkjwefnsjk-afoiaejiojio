//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int num_months) {
    double monthly_rate = interest_rate / 1200;
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    return monthly_payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int num_months) {
    double monthly_rate = interest_rate / 1200;
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double total_interest = monthly_payment * num_months - principal;
    return total_interest;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double principal, double interest_rate, int num_months) {
    double monthly_rate = interest_rate / 1200;
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double total_interest = monthly_payment * num_months - principal;
    double balance = principal;

    printf("Amortization Schedule\n");
    printf("--------------------\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");
    for(int i = 1; i <= num_months; i++) {
        double payment = monthly_payment;
        double interest = payment - (balance * monthly_rate);
        double principal_payment = payment - interest;
        balance -= principal_payment;

        printf("%d\t\t$%.2f\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", i, payment, interest, principal_payment, balance);
    }
}

int main() {
    double principal, interest_rate, num_months;
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter the number of months: ");
    scanf("%d", &num_months);

    double monthly_payment = calculate_monthly_payment(principal, interest_rate, num_months);
    double total_interest = calculate_total_interest(principal, interest_rate, num_months);

    printf("\nMonthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);

    calculate_amortization_schedule(principal, interest_rate, num_months);

    return 0;
}