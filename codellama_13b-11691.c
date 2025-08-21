//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: careful
/*
* A simple mortgage calculator program in C
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_IN_YEAR 12

// Function prototypes
void print_header();
double get_principal();
double get_interest_rate();
double get_monthly_payment();
double get_total_interest();
double get_total_paid();

int main() {
    double principal;
    double interest_rate;
    double monthly_payment;
    double total_interest;
    double total_paid;

    // Print the header
    print_header();

    // Get the principal amount
    principal = get_principal();

    // Get the interest rate
    interest_rate = get_interest_rate();

    // Calculate the monthly payment
    monthly_payment = get_monthly_payment(principal, interest_rate);

    // Calculate the total interest paid
    total_interest = get_total_interest(principal, interest_rate, monthly_payment);

    // Calculate the total amount paid
    total_paid = get_total_paid(principal, monthly_payment);

    // Print the results
    printf("Principal: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", interest_rate * 100);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);
    printf("Total Paid: $%.2f\n", total_paid);

    return 0;
}

// Function definitions
void print_header() {
    printf("Mortgage Calculator\n");
    printf("==================\n");
}

double get_principal() {
    double principal;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    return principal;
}

double get_interest_rate() {
    double interest_rate;

    printf("Enter the interest rate (as a decimal): ");
    scanf("%lf", &interest_rate);

    return interest_rate;
}

double get_monthly_payment(double principal, double interest_rate) {
    double monthly_payment;

    monthly_payment = principal * interest_rate / MONTHS_IN_YEAR;

    return monthly_payment;
}

double get_total_interest(double principal, double interest_rate, double monthly_payment) {
    double total_interest;

    total_interest = (principal * interest_rate) / (1 - pow(1 + interest_rate, -MONTHS_IN_YEAR));

    return total_interest;
}

double get_total_paid(double principal, double monthly_payment) {
    double total_paid;

    total_paid = (principal * MONTHS_IN_YEAR) + (MONTHS_IN_YEAR * monthly_payment);

    return total_paid;
}