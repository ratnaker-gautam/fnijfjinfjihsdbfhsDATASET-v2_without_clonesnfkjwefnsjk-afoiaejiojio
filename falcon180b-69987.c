//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate mortgage payments
double calculate_mortgage_payment(double principal, double interest_rate, int term) {
    double payment;
    // Formula to calculate mortgage payments
    payment = (principal * interest_rate) / (1 - pow(1 + interest_rate, -term));
    return payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term) {
    double total_interest;
    // Formula to calculate total interest paid
    total_interest = (principal * interest_rate * term) / (1 - pow(1 + interest_rate, -term));
    return total_interest;
}

int main() {
    double principal, interest_rate, term, payment, total_interest;
    int choice;

    // Initialize variables
    principal = 0;
    interest_rate = 0;
    term = 0;
    payment = 0;
    total_interest = 0;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter the term in years: ");
    scanf("%d", &term);

    // Calculate mortgage payment and total interest
    payment = calculate_mortgage_payment(principal, interest_rate, term);
    total_interest = calculate_total_interest(principal, interest_rate, term);

    // Display results
    printf("\nMortgage Payment: $%.2lf\n", payment);
    printf("Total Interest Paid: $%.2lf\n", total_interest);

    // Ask user if they want to calculate again
    printf("\nDo you want to calculate again? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        main();
    } else {
        printf("\nExiting program.\n");
        return 0;
    }

    return 0;
}