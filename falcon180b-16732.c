//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: thoughtful
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / (12 * 100);
    double num_months = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    return payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / (12 * 100);
    double num_months = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double total_interest = (payment * num_months) - principal;
    return total_interest;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / (12 * 100);
    double num_months = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));

    printf("Amortization Schedule:\n");
    printf("------------------------\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");
    printf("------------------------\n");

    for (int i = 1; i <= num_months; i++) {
        double balance = principal;
        double interest = balance * monthly_rate;
        double principal_payment = payment - interest;
        balance -= principal_payment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", i, payment, interest, principal_payment, balance);
    }
}

int main() {
    double principal, interest_rate, term;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter term (in years): ");
    scanf("%d", &term);

    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);

    printf("\nMonthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);

    calculate_amortization_schedule(principal, interest_rate, term);

    return 0;
}