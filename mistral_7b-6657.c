//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Struct for mortgage details
typedef struct {
    double principal;   // Loan amount
    double annual_rate; // Annual interest rate
    int term;           // Loan term in years
    int payments;       // Total number of payments
    double monthly_rate; // Monthly interest rate
    double first_payment; // First monthly payment
} mortgage;

// Function to calculate mortgage details
mortgage calculate_mortgage(double principal, double annual_rate, int term) {
    mortgage m;
    int i;

    m.principal = principal;
    m.annual_rate = annual_rate;
    m.term = term;

    m.payments = term * 12; // Total number of payments
    m.monthly_rate = annual_rate / 1200.0; // Monthly interest rate

    m.first_payment = m.principal * m.monthly_rate * (1 + m.monthly_rate) / (1 - pow(1 + m.monthly_rate, -m.term));

    for (i = 1; i < m.payments; i++) {
        m.first_payment += m.principal * m.monthly_rate * pow(1 + m.monthly_rate, -i);
    }

    return m;
}

int main() {
    double loan_amount;
    double annual_rate;
    int loan_term;

    printf("Enter loan amount: $");
    scanf("%lf", &loan_amount);
    printf("Enter annual interest rate (as decimal): %%");
    scanf("%lf", &annual_rate);
    printf("Enter loan term (in years): %d\n", &loan_term);

    mortgage m = calculate_mortgage(loan_amount, annual_rate, loan_term);

    printf("Loan Details:\n");
    printf("----------------------------------------------------------\n");
    printf("| Principal      | $%.2f |\n", m.principal);
    printf("| Annual Interest Rate | %.2f%% |\n", m.annual_rate * 100);
    printf("| Term            | %d years |\n", m.term);
    printf("| Total Payments  | %d |\n", m.payments);
    printf("| Monthly Payment | $%.2f |\n", m.first_payment / m.payments);

    return 0;
}