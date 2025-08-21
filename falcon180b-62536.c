//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: single-threaded
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term_in_months) {
    double monthly_rate = (interest_rate / 12) / 100;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term_in_months));
    return payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term_in_months, double monthly_payment) {
    double monthly_rate = (interest_rate / 12) / 100;
    double total_interest = (term_in_months * monthly_payment) - principal;
    return total_interest;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double principal, double interest_rate, int term_in_months, double monthly_payment) {
    double monthly_rate = (interest_rate / 12) / 100;
    int month = 1;
    double balance = principal;
    printf("Amortization Schedule:\n");
    printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
    for (int i = 0; i < term_in_months; i++) {
        double interest = balance * monthly_rate;
        double principal_payment = monthly_payment - interest;
        balance -= principal_payment;
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", month, monthly_payment, principal_payment, interest, balance);
        month++;
    }
}

int main() {
    // Get user input for principal, interest rate, and term in months
    double principal, interest_rate, term_in_months;
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Enter the term of the mortgage in months: ");
    scanf("%d", &term_in_months);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term_in_months);
    printf("Monthly payment: $%.2f\n", monthly_payment);

    // Calculate total interest paid
    double total_interest = calculate_total_interest(principal, interest_rate, term_in_months, monthly_payment);
    printf("Total interest paid: $%.2f\n", total_interest);

    // Calculate amortization schedule
    calculate_amortization_schedule(principal, interest_rate, term_in_months, monthly_payment);

    return 0;
}