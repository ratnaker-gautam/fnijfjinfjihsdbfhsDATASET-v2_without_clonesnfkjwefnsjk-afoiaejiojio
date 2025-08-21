//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>
#include <math.h>

void display_welcome_message() {
    printf("🎉 Welcome to the Happy Mortgage Calculator! 🎉\n");
    printf("Let's help you find out your monthly mortgage payment in a jiffy! 😊\n\n");
}

void get_user_input(float *principal, float *annual_rate, int *years) {
    printf("Please enter the total loan amount (Principal): $");
    scanf("%f", principal);
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%f", annual_rate);
    printf("Please enter the loan term (in years): ");
    scanf("%d", years);
}

float calculate_monthly_payment(float principal, float monthly_rate, int terms) {
    return (principal * monthly_rate) / (1 - pow((1 + monthly_rate), -terms));
}

void display_results(float monthly_payment) {
    printf("\n🎊 Your monthly mortgage payment is: $%.2f 🎊\n", monthly_payment);
    printf("Let's plan your happy journey towards owning your home! 🏡\n");
}

void thank_user() {
    printf("\nThank you for using the Happy Mortgage Calculator! 😄\n");
    printf("We wish you all the best with your future mortgage plans! 🌟\n");
}

int main() {
    float principal, annual_rate, monthly_rate;
    int years;

    display_welcome_message();
    get_user_input(&principal, &annual_rate, &years);

    // Convert annual rate to a monthly interest rate (decimal)
    monthly_rate = (annual_rate / 100) / 12;
    
    // Total number of payments (months)
    int terms = years * 12;

    // Calculate the monthly payment
    float monthly_payment = calculate_monthly_payment(principal, monthly_rate, terms);

    // Display the results
    display_results(monthly_payment);
    
    thank_user();

    return 0;
}