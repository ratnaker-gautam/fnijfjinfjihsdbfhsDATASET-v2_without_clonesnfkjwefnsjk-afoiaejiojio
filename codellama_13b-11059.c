//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: minimalist
// C Mortgage Calculator Example Program
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the monthly mortgage payment
float calculate_monthly_payment(float principal, float interest_rate, int years) {
    float monthly_interest_rate = interest_rate / 12.0;
    float months = years * 12;
    float payment = principal * (monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -months)));
    return payment;
}

// Function to calculate the total interest paid over the life of the loan
float calculate_total_interest(float principal, float interest_rate, int years) {
    float monthly_interest_rate = interest_rate / 12.0;
    float months = years * 12;
    float total_interest = (principal * (monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -months)))) - principal;
    return total_interest;
}

// Function to calculate the number of months it takes to pay off the loan
int calculate_months_to_pay_off(float principal, float interest_rate, int years) {
    float monthly_interest_rate = interest_rate / 12.0;
    float months = years * 12;
    float total_interest = (principal * (monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -months)))) - principal;
    int months_to_pay_off = ceil(total_interest / (principal * monthly_interest_rate));
    return months_to_pay_off;
}

// Function to calculate the total amount paid over the life of the loan
float calculate_total_paid(float principal, float interest_rate, int years) {
    float monthly_interest_rate = interest_rate / 12.0;
    float months = years * 12;
    float total_interest = (principal * (monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -months)))) - principal;
    float total_paid = total_interest + principal;
    return total_paid;
}

// Main function
int main() {
    // Ask for input
    float principal = 0;
    float interest_rate = 0;
    int years = 0;
    printf("Enter the principal amount: ");
    scanf("%f", &principal);
    printf("Enter the interest rate: ");
    scanf("%f", &interest_rate);
    printf("Enter the number of years: ");
    scanf("%d", &years);

    // Calculate the monthly payment, total interest, number of months to pay off, and total amount paid
    float monthly_payment = calculate_monthly_payment(principal, interest_rate, years);
    float total_interest = calculate_total_interest(principal, interest_rate, years);
    int months_to_pay_off = calculate_months_to_pay_off(principal, interest_rate, years);
    float total_paid = calculate_total_paid(principal, interest_rate, years);

    // Print the results
    printf("Monthly payment: %.2f\n", monthly_payment);
    printf("Total interest paid: %.2f\n", total_interest);
    printf("Number of months to pay off: %d\n", months_to_pay_off);
    printf("Total amount paid: %.2f\n", total_paid);

    return 0;
}