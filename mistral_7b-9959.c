//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Define some constants for the mortgage calculator
#define MONTHS_PER_YEAR 12
#define DEFAULT_INTEREST_RATE 0.05
#define DEFAULT_LOAN_TERM 30
#define DEFAULT_PRINCIPAL 200000.0
#define MAX_NAME_LENGTH 50

// Define a struct to store mortgage information
typedef struct mortgage {
    double principal;
    double interest_rate;
    int term;
    char name[MAX_NAME_LENGTH];
} mortgage_t;

// Function to calculate monthly mortgage payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / MONTHS_PER_YEAR;
    double num_payments = term * MONTHS_PER_YEAR;
    double monthly_payment = principal * monthly_rate * (pow(1 + monthly_rate, num_payments) / (pow(1 + monthly_rate, num_payments) - 1));
    return monthly_payment;
}

// Function to print mortgage information
void print_mortgage_info(mortgage_t mortgage) {
    printf("Mortgage Information:\n");
    printf("Name: %s\n", mortgage.name);
    printf("Principal: $%.2f\n", mortgage.principal);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate * 100);
    printf("Term: %d years\n", mortgage.term);
    printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(mortgage.principal, mortgage.interest_rate, mortgage.term));
}

// Main function to take user input and create a mortgage object
int main() {
    mortgage_t my_mortgage;
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter your name: ");
    fgets(my_mortgage.name, MAX_NAME_LENGTH, stdin);
    // Remove newline character from fgets input
    int len = strlen(my_mortgage.name);
    if (len > 0 && my_mortgage.name[len - 1] == '\n') {
        my_mortgage.name[len - 1] = '\0';
    }
    printf("Enter principal amount: $");
    scanf("%lf", &my_mortgage.principal);
    printf("Enter interest rate (as a decimal): ");
    scanf("%lf", &my_mortgage.interest_rate);
    printf("Enter loan term (in years): ");
    scanf("%d", &my_mortgage.term);
    printf("\n");
    print_mortgage_info(my_mortgage);
    return 0;
}