//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MORTGAGE_CALCULATOR_VERSION "1.0.0"

// Define the mortgage calculator struct
typedef struct {
    double principal;  // The amount of money borrowed
    double interest_rate;  // The annual interest rate
    int term;  // The number of years of the loan
    double monthly_payment;  // The monthly payment amount
    double total_interest;  // The total amount of interest paid over the life of the loan
    double total_cost;  // The total cost of the loan (principal + interest)
} mortgage_calculator;

// Define the function to calculate the monthly payment
double calculate_monthly_payment(mortgage_calculator *mc) {
    double r = mc->interest_rate / 1200;  // Convert the annual interest rate to a monthly rate
    double n = mc->term * 12;  // Convert the number of years to the number of months
    mc->monthly_payment = mc->principal * r * pow((1 + r), n) / (pow((1 + r), n) - 1);
    return mc->monthly_payment;
}

// Define the function to calculate the total interest
double calculate_total_interest(mortgage_calculator *mc) {
    mc->total_interest = mc->monthly_payment * mc->term * 12 - mc->principal;
    return mc->total_interest;
}

// Define the function to calculate the total cost
double calculate_total_cost(mortgage_calculator *mc) {
    mc->total_cost = mc->principal + mc->total_interest;
    return mc->total_cost;
}

// Define the function to print the mortgage calculator results
void print_mortgage_calculator_results(mortgage_calculator *mc) {
    printf("Mortgage Calculator Results\n");
    printf("-------------------------\n");
    printf("Principal: $%.2f\n", mc->principal);
    printf("Interest Rate: %.2f%%\n", mc->interest_rate);
    printf("Term: %d years\n", mc->term);
    printf("Monthly Payment: $%.2f\n", mc->monthly_payment);
    printf("Total Interest: $%.2f\n", mc->total_interest);
    printf("Total Cost: $%.2f\n", mc->total_cost);
}

// Define the main function
int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were passed in
    if (argc != 5) {
        printf("Usage: %s <principal> <interest_rate> <term> <output_file>\n", argv[0]);
        return 1;
    }

    // Convert the command line arguments to doubles
    double principal = atof(argv[1]);
    double interest_rate = atof(argv[2]);
    int term = atoi(argv[3]);

    // Validate the input
    if (principal <= 0) {
        printf("Error: The principal must be greater than zero.\n");
        return 1;
    }
    if (interest_rate <= 0) {
        printf("Error: The interest rate must be greater than zero.\n");
        return 1;
    }
    if (term <= 0) {
        printf("Error: The term must be greater than zero.\n");
        return 1;
    }

    // Create a mortgage calculator struct
    mortgage_calculator mc;
    mc.principal = principal;
    mc.interest_rate = interest_rate;
    mc.term = term;

    // Calculate the monthly payment, total interest, and total cost
    calculate_monthly_payment(&mc);
    calculate_total_interest(&mc);
    calculate_total_cost(&mc);

    // Print the mortgage calculator results
    print_mortgage_calculator_results(&mc);

    // Save the mortgage calculator results to a file
    FILE *fp = fopen(argv[4], "w");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }
    fprintf(fp, "Mortgage Calculator Results\n");
    fprintf(fp, "-------------------------\n");
    fprintf(fp, "Principal: $%.2f\n", mc.principal);
    fprintf(fp, "Interest Rate: %.2f%%\n", mc.interest_rate);
    fprintf(fp, "Term: %d years\n", mc.term);
    fprintf(fp, "Monthly Payment: $%.2f\n", mc.monthly_payment);
    fprintf(fp, "Total Interest: $%.2f\n", mc.total_interest);
    fprintf(fp, "Total Cost: $%.2f\n", mc.total_cost);
    fclose(fp);

    return 0;
}