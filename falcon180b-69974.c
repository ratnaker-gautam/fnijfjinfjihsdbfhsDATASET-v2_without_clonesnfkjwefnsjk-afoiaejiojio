//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: futuristic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_TERM 30 // Maximum number of mortgage terms
#define MAX_AMOUNT 100000000 // Maximum mortgage amount
#define MAX_RATE 100 // Maximum interest rate (as a percentage)
#define MAX_YEARS 30 // Maximum number of years
#define MIN_TERM 1
#define MIN_AMOUNT 1000
#define MIN_RATE 1
#define MIN_YEARS 1
#define TERM_STEP 1
#define AMOUNT_STEP 1000
#define RATE_STEP 0.1
#define YEARS_STEP 1

int main() {
    int term, amount, rate;
    double monthly_payment, total_payment, total_interest;
    char input[10];

    // Initialize variables
    term = MIN_TERM;
    amount = MIN_AMOUNT;
    rate = MIN_RATE;
    monthly_payment = 0;
    total_payment = 0;
    total_interest = 0;

    // Get user input
    printf("Welcome to the futuristic mortgage calculator!\n");
    printf("Please enter the mortgage amount:\n");
    scanf("%d", &amount);
    printf("Please enter the interest rate (as a percentage):\n");
    scanf("%d", &rate);
    printf("Please enter the mortgage term (in years):\n");
    scanf("%d", &term);

    // Calculate monthly payment
    monthly_payment = (rate / 1200) * amount * pow(1 + (rate / 1200), term * 12);

    // Calculate total payment and total interest
    total_payment = monthly_payment * term * 12;
    total_interest = total_payment - amount;

    // Print results
    printf("\nMonthly payment: $%.2f\n", monthly_payment);
    printf("Total payment: $%.2f\n", total_payment);
    printf("Total interest: $%.2f\n", total_interest);

    return 0;
}