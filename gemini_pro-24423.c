//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Linus Torvalds
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linus Torvalds-style variable names
int main_argc;
char **main_argv;
bool main_quiet;
bool main_verbose;
bool main_help;

// Function prototypes
void print_usage(void);
double calculate_monthly_payment(double principal, double interest_rate, int num_years);

int main(int argc, char **argv)
{
    // Parse command line arguments
    main_argc = argc;
    main_argv = argv;
    main_quiet = false;
    main_verbose = false;
    main_help = false;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-q")) {
            main_quiet = true;
        } else if (!strcmp(argv[i], "-v")) {
            main_verbose = true;
        } else if (!strcmp(argv[i], "-h")) {
            main_help = true;
        } else {
            fprintf(stderr, "Invalid argument: %s\n", argv[i]);
            print_usage();
            return 1;
        }
    }

    // Print help if requested
    if (main_help) {
        print_usage();
        return 0;
    }

    // Get input from user
    double principal;
    double interest_rate;
    int num_years;
    if (!main_quiet) {
        printf("Enter the principal amount: ");
        scanf("%lf", &principal);
        printf("Enter the annual interest rate (in percent): ");
        scanf("%lf", &interest_rate);
        printf("Enter the number of years: ");
        scanf("%d", &num_years);
    }

    // Calculate the monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, num_years);

    // Print the result
    if (!main_quiet) {
        printf("The monthly payment is: $%.2f\n", monthly_payment);
    }

    return 0;
}

void print_usage(void)
{
    printf("Usage: %s [OPTIONS]\n", main_argv[0]);
    printf("Options:\n");
    printf("  -q  Quiet mode (suppress output)\n");
    printf("  -v  Verbose mode (print additional information)\n");
    printf("  -h  Print this help message\n");
}

double calculate_monthly_payment(double principal, double interest_rate, int num_years)
{
    // Convert annual interest rate to monthly interest rate
    double monthly_interest_rate = interest_rate / 12 / 100;

    // Calculate the monthly payment
    double monthly_payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -num_years * 12));

    return monthly_payment;
}