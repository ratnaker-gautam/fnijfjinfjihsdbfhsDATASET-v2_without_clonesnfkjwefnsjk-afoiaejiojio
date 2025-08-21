//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>

#define MAX_INPUT_LEN 100

void clear_input_buffer() {
    while (getchar() != '\n');
}

double calculate_monthly_payment(double principal, double annual_interest_rate, int years) {
    double monthly_interest_rate = annual_interest_rate / 100 / 12;
    int number_of_payments = years * 12;

    if (annual_interest_rate == 0) {
        return principal / number_of_payments;
    }

    return (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_payments));
}

void print_amortization_schedule(double principal, double annual_interest_rate, int years) {
    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);
    double monthly_interest_rate = annual_interest_rate / 100 / 12;
    double balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("Payment No.\tPayment\t\tPrincipal\tInterest\tBalance\n");
    printf("---------------------------------------------------------------\n");

    for (int payment_number = 1; payment_number <= years * 12; payment_number++) {
        double interest_payment = balance * monthly_interest_rate;
        double principal_payment = monthly_payment - interest_payment;

        balance -= principal_payment;

        printf("%-12d\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", 
               payment_number, monthly_payment, principal_payment, interest_payment, balance);
    }

    printf("---------------------------------------------------------------\n");
}

int main() {
    double principal;
    double annual_interest_rate;
    int years;

    printf("Welcome to the C Mortgage Calculator!\n");
    printf("Please enter the following details:\n");

    printf("Principal Amount (Loan Amount): ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number for Principal Amount: ");
        clear_input_buffer();
    }

    printf("Annual Interest Rate (in percentage): ");
    while (scanf("%lf", &annual_interest_rate) != 1 || annual_interest_rate < 0) {
        printf("Invalid input. Please enter a non-negative number for Annual Interest Rate: ");
        clear_input_buffer();
    }

    printf("Loan Term (in years): ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input. Please enter a positive number for Loan Term in years: ");
        clear_input_buffer();
    }

    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);

    printf("\nMonthly Payment: %.2f\n", monthly_payment);
    
    print_amortization_schedule(principal, annual_interest_rate, years);
    
    printf("Thank you for using the Mortgage Calculator. Goodbye!\n");

    return 0;
}