//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function to calculate mortgage payment using Riemann Sum Method
double riemann_mortgage(double principal, double annual_rate, double years, double payments_per_year) {
    double total_payments = payments_per_year * years;
    double sum = 0;
    double width = 1.0;
    double i;
    double current_payment;

    for (i = 0; i <= total_payments; i++) {
        double rate = annual_rate / 100.0 / 12.0;
        double power = pow(1 + rate, -i/payments_per_year);
        current_payment = (principal * rate * pow(1 + rate, -total_payments)) / (pow(1 + rate, -total_payments) - 1);
        sum += current_payment * width;
        width += 1.0;
    }

    return sum;
}

// Function to print mortgage details
void print_mortgage(double principal, double annual_rate, double years, double payments_per_year, double monthly_payment) {
    printf("\nMORTGAGE CALCULATOR:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Annual Interest Rate: %%.2f%%\n", annual_rate);
    printf("Number of Years: %d\n", years);
    printf("Number of Payments per Year: %d\n", payments_per_year);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Payments: $%.2f\n", monthly_payment * 12 * years);
}

int main(int argc, char *argv[]) {
    if (argc != 6) {
        printf("Usage: %s <principal> <annual_rate> <years> <payments_per_year>\n", argv[0]);
        return 1;
    }

    double principal = atof(argv[1]);
    double annual_rate = atof(argv[2]);
    int years = atoi(argv[3]);
    int payments_per_year = atoi(argv[5]);

    if (payments_per_year != 12) {
        printf("Error: Number of payments per year must be 12 for monthly payments.\n");
        return 1;
    }

    double monthly_payment = riemann_mortgage(principal, annual_rate, years, 12);
    print_mortgage(principal, annual_rate, years, 12, monthly_payment);

    return 0;
}