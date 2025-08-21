//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: recursive
#include <stdio.h>
#include <math.h>

// Function to calculate mortgage payment
double mortgage_payment(double p, double r, int n) {
    double q = pow(1 + r, n);
    double m = p * r / (q - 1);
    return m;
}

// Function to calculate total interest paid
double total_interest_paid(double p, double r, int n) {
    double q = pow(1 + r, n);
    double m = p * r / (q - 1);
    double t = p * q / (q - 1);
    return t - p;
}

// Function to calculate total cost of mortgage
double total_cost_of_mortgage(double p, double r, int n) {
    double q = pow(1 + r, n);
    double m = p * r / (q - 1);
    double t = p * q / (q - 1);
    return t;
}

int main() {
    double principal, rate, term;
    int n;

    // Get user input for principal, rate, and term
    printf("Enter principal amount: ");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &rate);
    printf("Enter term in years: ");
    scanf("%d", &n);

    // Calculate and display mortgage payment
    double payment = mortgage_payment(principal, rate, n);
    printf("Mortgage payment: $%.2lf\n", payment);

    // Calculate and display total interest paid
    double interest_paid = total_interest_paid(principal, rate, n);
    printf("Total interest paid: $%.2lf\n", interest_paid);

    // Calculate and display total cost of mortgage
    double cost_of_mortgage = total_cost_of_mortgage(principal, rate, n);
    printf("Total cost of mortgage: $%.2lf\n", cost_of_mortgage);

    return 0;
}