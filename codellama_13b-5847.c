//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
/*
* A unique C Mortgage Calculator example program in an immersive style.
*
* Author: [Your Name]
* Date: [Today's Date]
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure for a mortgage
typedef struct {
    double principal;
    double interest_rate;
    double loan_term;
    double monthly_payment;
} Mortgage;

// Function to calculate the monthly payment for a mortgage
double calculate_monthly_payment(Mortgage *m) {
    double monthly_interest_rate = m->interest_rate / 12;
    double monthly_payment = (m->principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -m->loan_term));
    return monthly_payment;
}

// Function to calculate the total payment for a mortgage
double calculate_total_payment(Mortgage *m) {
    double total_payment = 0;
    for (int i = 0; i < m->loan_term; i++) {
        total_payment += calculate_monthly_payment(m);
    }
    return total_payment;
}

// Function to calculate the total interest paid for a mortgage
double calculate_total_interest(Mortgage *m) {
    double total_interest = 0;
    for (int i = 0; i < m->loan_term; i++) {
        total_interest += calculate_monthly_payment(m) - m->principal;
    }
    return total_interest;
}

// Function to print the results of a mortgage calculation
void print_results(Mortgage *m) {
    printf("Mortgage Calculation Results\n");
    printf("-------------------------\n");
    printf("Principal: $%.2f\n", m->principal);
    printf("Interest Rate: %f\n", m->interest_rate);
    printf("Loan Term: %f years\n", m->loan_term);
    printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(m));
    printf("Total Payment: $%.2f\n", calculate_total_payment(m));
    printf("Total Interest Paid: $%.2f\n", calculate_total_interest(m));
}

int main() {
    Mortgage m;
    m.principal = 100000;
    m.interest_rate = 0.05;
    m.loan_term = 30;
    print_results(&m);
    return 0;
}