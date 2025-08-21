//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>

#define MAX_INPUT_LENGTH 100

void clear_buffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

double calculate_monthly_payment(double principal, double annual_interest_rate, int number_of_payments) {
    double monthly_interest_rate = annual_interest_rate / 100 / 12;
    if (annual_interest_rate == 0) { // Avoid division by zero
        return principal / number_of_payments;
    }
    return (principal * monthly_interest_rate) /
           (1 - pow((1 + monthly_interest_rate), -number_of_payments));
}

void print_amortization_schedule(double principal, double annual_interest_rate, int number_of_payments) {
    double balance = principal;
    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, number_of_payments);
    double monthly_interest_rate = annual_interest_rate / 100 / 12;

    printf("\nAmortization Schedule:\n");
    printf("Payment No.\tPayment\t\tPrincipal\tInterest\tBalance\n");
    printf("-------------------------------------------------------------\n");

    for (int i = 1; i <= number_of_payments; i++) {
        double interest = balance * monthly_interest_rate;
        double principal_payment = monthly_payment - interest;

        balance -= principal_payment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n",
               i, monthly_payment, principal_payment, interest, balance > 0 ? balance : 0);
    }
}

void get_input(double *principal, double *annual_interest_rate, int *number_of_payments) {
    printf("Enter the loan principal (amount): ");
    while (scanf("%lf", principal) != 1 || *principal <= 0) {
        printf("Please enter a valid positive number for the principal: ");
        clear_buffer();
    }

    printf("Enter the annual interest rate (percentage): ");
    while (scanf("%lf", annual_interest_rate) != 1 || *annual_interest_rate < 0) {
        printf("Please enter a valid non-negative number for the interest rate: ");
        clear_buffer();
    }

    printf("Enter the number of payments (months): ");
    while (scanf("%d", number_of_payments) != 1 || *number_of_payments <= 0) {
        printf("Please enter a valid positive integer for the number of payments: ");
        clear_buffer();
    }
}

int main() {
    double principal = 0.0;
    double annual_interest_rate = 0.0;
    int number_of_payments = 0;

    printf("Welcome to the Mortgage Calculator!\n");
    get_input(&principal, &annual_interest_rate, &number_of_payments);

    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, number_of_payments);
    printf("\nMonthly Payment: %.2f\n", monthly_payment);

    print_amortization_schedule(principal, annual_interest_rate, number_of_payments);

    return 0;
}