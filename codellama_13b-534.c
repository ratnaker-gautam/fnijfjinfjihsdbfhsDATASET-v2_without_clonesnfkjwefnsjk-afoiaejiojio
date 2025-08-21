//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the mortgage struct
struct Mortgage {
    float principal;
    float interest;
    int term;
    int monthlyPayment;
};

// Function to calculate the monthly payment
float calculateMonthlyPayment(struct Mortgage *m) {
    return (m->principal * m->interest) / (1 - pow(1 + m->interest, -m->term));
}

// Function to calculate the total amount paid
float calculateTotalAmountPaid(struct Mortgage *m) {
    return calculateMonthlyPayment(m) * m->term;
}

// Function to calculate the total interest paid
float calculateTotalInterestPaid(struct Mortgage *m) {
    return calculateTotalAmountPaid(m) - m->principal;
}

// Function to print the results
void printResults(struct Mortgage *m) {
    printf("Monthly Payment: $%.2f\n", calculateMonthlyPayment(m));
    printf("Total Amount Paid: $%.2f\n", calculateTotalAmountPaid(m));
    printf("Total Interest Paid: $%.2f\n", calculateTotalInterestPaid(m));
}

int main() {
    struct Mortgage m;

    // Get the principal amount
    printf("Enter the principal amount: ");
    scanf("%f", &m.principal);

    // Get the interest rate
    printf("Enter the interest rate: ");
    scanf("%f", &m.interest);

    // Get the term in years
    printf("Enter the term in years: ");
    scanf("%d", &m.term);

    // Calculate the monthly payment and total amount paid
    m.monthlyPayment = calculateMonthlyPayment(&m);
    m.principal = calculateTotalAmountPaid(&m);

    // Print the results
    printResults(&m);

    return 0;
}