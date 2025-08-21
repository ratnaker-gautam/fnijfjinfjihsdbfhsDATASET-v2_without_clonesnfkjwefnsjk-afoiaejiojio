//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to store the mortgage information
typedef struct {
    double principal;
    double interest_rate;
    int years;
    double monthly_payment;
} mortgage_info;

// Function to calculate the monthly payment
double calculate_monthly_payment(mortgage_info *info) {
    double monthly_interest_rate = info->interest_rate / 12;
    int months = info->years * 12;
    double numerator = monthly_interest_rate * pow((1 + monthly_interest_rate), months);
    double denominator = pow((1 + monthly_interest_rate), months) - 1;
    return (numerator / denominator) * info->principal;
}

// Function to print the mortgage information
void print_mortgage_info(mortgage_info *info) {
    printf("Principal: $%.2f\n", info->principal);
    printf("Interest rate: %.2f%%\n", info->interest_rate * 100);
    printf("Years: %d\n", info->years);
    printf("Monthly payment: $%.2f\n", info->monthly_payment);
}

// Function to get the user input
void get_user_input(mortgage_info *info) {
    printf("Enter the loan amount: ");
    scanf("%lf", &info->principal);
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &info->interest_rate);
    printf("Enter the loan term (in years): ");
    scanf("%d", &info->years);
}

// Main function
int main() {
    // Create a mortgage_info struct
    mortgage_info info;

    // Get the user input
    get_user_input(&info);

    // Calculate the monthly payment
    info.monthly_payment = calculate_monthly_payment(&info);

    // Print the mortgage information
    print_mortgage_info(&info);

    return 0;
}