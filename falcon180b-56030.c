//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: authentic
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int num_months) {
    double payment = (principal * interest_rate) / (1 - pow(1 + interest_rate, -num_months));
    return payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int num_months) {
    double payment = calculate_monthly_payment(principal, interest_rate, num_months);
    double total_interest = (payment * num_months) - principal;
    return total_interest;
}

// Function to calculate amortization schedule
void generate_amortization_schedule(double principal, double interest_rate, int num_months) {
    printf("Amortization Schedule:\n");
    printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
    int month = 1;
    double balance = principal;
    while (month <= num_months) {
        double payment = calculate_monthly_payment(principal, interest_rate, num_months);
        double interest = payment - (balance * interest_rate);
        balance -= payment;
        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", month, payment, principal, interest, balance);
        month++;
    }
}

int main() {
    double principal, interest_rate, num_months;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter the loan term in months: ");
    scanf("%d", &num_months);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, num_months);

    // Calculate total interest paid
    double total_interest = calculate_total_interest(principal, interest_rate, num_months);

    // Display results
    printf("\nMonthly Payment: %.2f\n", monthly_payment);
    printf("Total Interest Paid: %.2f\n", total_interest);

    // Generate amortization schedule
    generate_amortization_schedule(principal, interest_rate, num_months);

    return 0;
}