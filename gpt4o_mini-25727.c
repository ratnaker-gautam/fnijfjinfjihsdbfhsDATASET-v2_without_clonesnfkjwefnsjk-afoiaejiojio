//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LENGTH 256
#define MINTIME 12 // Minimum loan term in months
#define MAXTIME 360 // Maximum loan term in months

void cyberpunk_header() {
    printf("=========================================\n");
    printf("   Welcome to the Neon City Mortgage    \n");
    printf("  Calculator of the Fractured Future    \n");
    printf("=========================================\n");
    printf("    Unleash your dreams in the neon-lit   \n");
    printf("                 underworld                \n");
    printf("=========================================\n\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int months) {
    double monthly_rate = annual_rate / (12 * 100); // Convert annual rate from percentage
    return principal * (monthly_rate * pow(1 + monthly_rate, months)) / (pow(1 + monthly_rate, months) - 1);
}

void display_payment_schedule(double principal, double annual_rate, int months) {
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, months);
    double total_repayed = monthly_payment * months;
    double total_interest = total_repayed - principal;

    printf("Monthly Payment: %.2f \n", monthly_payment);
    printf("Total Payment Over Loan Term: %.2f \n", total_repayed);
    printf("Total Interest Paid: %.2f \n\n", total_interest);
    
    printf("==== Payment Schedule ====\n");

    for(int month = 1; month <= months; month++) {
        printf("Payment for Month %d: %.2f\n", month, monthly_payment);
    }
    printf("==========================\n");
}

void get_user_input(double *principal, double *annual_rate, int *months) {
    char input[MAX_LENGTH];

    printf("Enter the Principal Amount (in USD): ");
    fgets(input, MAX_LENGTH, stdin);
    *principal = atof(input);

    printf("Enter the Annual Interest Rate (%): ");
    fgets(input, MAX_LENGTH, stdin);
    *annual_rate = atof(input);

    printf("Enter the Loan Term (in months, %d-%d): ", MINTIME, MAXTIME);
    fgets(input, MAX_LENGTH, stdin);
    *months = atoi(input);

    if (*months < MINTIME || *months > MAXTIME) {
        printf("Invalid Loan Term. Please ensure it's between %d and %d months.\n", MINTIME, MAXTIME);
        exit(1);
    }
}

int main() {
    cyberpunk_header();

    double principal = 0.0;
    double annual_rate = 0.0;
    int months = 0;

    get_user_input(&principal, &annual_rate, &months);
    display_payment_schedule(principal, annual_rate, months);

    return 0;
}