//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

// Define the surrealist mortgage calculator function
void surrealist_mortgage_calculator() {
    // Initialize variables
    double principal, interest_rate, term, payment, total_payment;
    char input[100];

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random principal amount between $50,000 and $1,000,000
    principal = 50000 + (rand() % 950000);

    // Generate a random interest rate between 2% and 10%
    interest_rate = 2.0 + (rand() % 8) / 100.0;

    // Generate a random term length between 10 and 30 years
    term = 10 + rand() % 21;

    // Calculate the monthly payment based on the principal, interest rate, and term
    payment = principal * (interest_rate / 1200) * pow(1 + (interest_rate / 1200), term * 12);

    // Calculate the total payment, including principal and interest
    total_payment = payment * term * 12;

    // Print the surrealist mortgage calculator results
    printf("Surrealist Mortgage Calculator Results:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", interest_rate * 100);
    printf("Term: %d years\n", term);
    printf("Monthly Payment: $%.2f\n", payment);
    printf("Total Payment: $%.2f\n", total_payment);

    // Ask the user if they want to try again
    printf("\nDo you want to try again? (y/n): ");
    scanf("%s", input);

    // If the user wants to try again, call the function recursively
    if (strcmp(input, "y") == 0 || strcmp(input, "Y") == 0) {
        surrealist_mortgage_calculator();
    }
}

// Call the surrealist mortgage calculator function
int main() {
    surrealist_mortgage_calculator();
    return 0;
}