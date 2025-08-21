//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate the monthly payment of a mortgage
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double payment = principal * (interest_rate / (12 * 100)) * pow(1 + (interest_rate / (12 * 100)), 12 * term);
    return payment;
}

// Function to calculate the total interest paid on a mortgage
double calculate_total_interest(double principal, double interest_rate, int term) {
    double payment = principal * (interest_rate / (12 * 100)) * pow(1 + (interest_rate / (12 * 100)), 12 * term);
    double total_interest = payment - principal;
    return total_interest;
}

// Function to calculate the amortization schedule for a mortgage
void calculate_amortization_schedule(double principal, double interest_rate, int term) {
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);
    double balance = principal;

    printf("Amortization Schedule:\n");
    printf("-----------------------\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");
    printf("-----------------------\n");

    for (int i = 1; i <= term; i++) {
        double interest = balance * (interest_rate / (12 * 100));
        double principal_payment = monthly_payment - interest;
        balance -= principal_payment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", i, monthly_payment, interest, principal_payment, balance);
    }

    printf("\nTotal Interest Paid: %.2f\n", total_interest);
}

int main() {
    double principal, interest_rate, term;

    // Prompt the user for the mortgage details
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter the term of the mortgage (in years): ");
    scanf("%d", &term);

    // Calculate and display the monthly payment, total interest paid, and amortization schedule
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);
    calculate_amortization_schedule(principal, interest_rate, term);

    return 0;
}