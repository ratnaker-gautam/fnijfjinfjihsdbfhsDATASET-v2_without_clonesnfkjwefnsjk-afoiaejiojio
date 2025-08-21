//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <math.h>

// Constants
#define DEFAULT_LOAN_TERM    30  // years
#define DEFAULT_INTEREST_RATE 5.0 // %

// Data types
typedef struct {
    double principal;      // amount borrowed
    double interest_rate;  // % per year
    int term;             // years
    double payment;        // $ per month
    double balance;        // $ remaining
} mortgage_t;

// Function prototypes
void print_mortgage(mortgage_t *m);
void calculate_payment(mortgage_t *m);

int main() {
    // Initialize mortgage struct with default values
    mortgage_t m = {
        .principal = 200000.0,
        .interest_rate = DEFAULT_INTEREST_RATE,
        .term = DEFAULT_LOAN_TERM,
    };

    // Print mortgage info before calculation
    printf("Original mortgage:\n");
    print_mortgage(&m);

    // Calculate monthly payment
    calculate_payment(&m);

    // Print mortgage info after calculation
    printf("\nUpdated mortgage:\n");
    print_mortgage(&m);

    return 0;
}

void print_mortgage(mortgage_t *m) {
    printf("Principal:        $%.2f\n", m->principal);
    printf("Interest rate:    %.2f%%\n", m->interest_rate);
    printf("Loan term:        %d years\n", m->term);
    printf("Monthly payment:   $%.2f\n", m->payment);
    printf("Remaining balance: $%.2f\n", m->balance);
}

void calculate_payment(mortgage_t *m) {
    // Calculate monthly interest rate
    double monthly_interest_rate = m->interest_rate / 100.0 / 12.0;

    // Calculate monthly payment
    m->payment = (monthly_interest_rate * m->principal) / (1 - pow(1 + monthly_interest_rate, -m->term * 12));

    // Update remaining balance
    m->balance = m->principal;
}