//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multivariable
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

//Function to calculate monthly payment
double calculate_monthly_payment(double loan_amount, double interest_rate, int years) {
    double monthly_rate = interest_rate / (12 * 100);
    double n = years * 12;
    double pv = -loan_amount;
    double pmt = 0;
    double fv = 0;
    double result = 0;

    result = pv * pow(1 + monthly_rate, n) / (1 - pow(1 + monthly_rate, n));
    pmt = result * monthly_rate;

    return pmt;
}

//Function to calculate total interest paid
double calculate_total_interest(double loan_amount, double interest_rate, int years) {
    double n = years * 12;
    double pv = -loan_amount;
    double pmt = 0;
    double fv = 0;
    double result = 0;

    result = pv * pow(1 + interest_rate, n) / (1 - pow(1 + interest_rate, n));
    double total_payment = result * interest_rate;

    return total_payment - loan_amount;
}

int main() {
    double loan_amount, interest_rate, years;
    printf("Enter the loan amount: ");
    scanf("%lf", &loan_amount);
    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Enter the number of years: ");
    scanf("%d", &years);

    //Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, years);
    printf("\nMonthly Payment: $%.2lf\n", monthly_payment);

    //Calculate total interest paid
    double total_interest = calculate_total_interest(loan_amount, interest_rate, years);
    printf("Total Interest Paid: $%.2lf\n", total_interest);

    return 0;
}