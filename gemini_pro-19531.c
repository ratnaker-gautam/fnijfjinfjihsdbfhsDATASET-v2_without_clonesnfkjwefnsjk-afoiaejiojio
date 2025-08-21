//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a mortgage
typedef struct {
    double principal;       // The amount of money borrowed
    double interest_rate;   // The annual interest rate, as a percentage
    int term;              // The number of years of the loan
    double payment;        // The monthly payment
    double balance;        // The remaining balance on the loan
} mortgage;

// Function to calculate the monthly payment
double calculate_payment(mortgage *m) {
    // Calculate the monthly interest rate
    double monthly_interest_rate = m->interest_rate / 1200;

    // Calculate the number of months in the loan
    int num_months = m->term * 12;

    // Calculate the monthly payment
    m->payment = (m->principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -num_months));

    return m->payment;
}

// Function to calculate the remaining balance
double calculate_balance(mortgage *m, int month) {
    // Calculate the monthly interest rate
    double monthly_interest_rate = m->interest_rate / 1200;

    // Calculate the remaining balance
    m->balance = m->principal * pow(1 + monthly_interest_rate, month) - m->payment * (pow(1 + monthly_interest_rate, month) - 1) / monthly_interest_rate;

    return m->balance;
}

// Function to print the mortgage amortization schedule
void print_amortization_schedule(mortgage *m) {
    // Calculate the monthly payment
    calculate_payment(m);

    // Print the header
    printf("%s\t%s\t%s\t%s\n", "Month", "Payment", "Interest", "Principal", "Balance");

    // Print the amortization schedule
    for (int month = 1; month <= m->term * 12; month++) {
        // Calculate the interest paid this month
        double interest_paid = m->balance * m->interest_rate / 1200;

        // Calculate the principal paid this month
        double principal_paid = m->payment - interest_paid;

        // Calculate the remaining balance
        m->balance -= principal_paid;

        // Print the row
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", month, m->payment, interest_paid, principal_paid, m->balance);
    }
}

// Function to get user input
void get_user_input(mortgage *m) {
    // Get the principal
    printf("Enter the principal: ");
    scanf("%lf", &m->principal);

    // Get the interest rate
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &m->interest_rate);

    // Get the term
    printf("Enter the term (in years): ");
    scanf("%d", &m->term);
}

// Main function
int main() {
    // Create a mortgage
    mortgage m;

    // Get user input
    get_user_input(&m);

    // Calculate the monthly payment
    calculate_payment(&m);

    // Print the mortgage amortization schedule
    print_amortization_schedule(&m);

    return 0;
}