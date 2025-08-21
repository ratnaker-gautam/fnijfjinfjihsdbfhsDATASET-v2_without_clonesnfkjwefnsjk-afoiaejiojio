//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.141592653589

int main() {
    float principal, interest_rate, monthly_rate, total_interest, monthly_payment, num_years, num_months;
    int payment_type;

    printf("Welcome to the Futuristic Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%f", &principal);

    printf("Please enter the interest rate (as a decimal): ");
    scanf("%f", &interest_rate);

    printf("Please enter the term of the mortgage in years: ");
    scanf("%d", &num_years);

    printf("Please select your payment type:\n");
    printf("1. Monthly\n2. Bi-weekly\n3. Weekly\n");
    scanf("%d", &payment_type);

    switch(payment_type) {
        case 1:
            num_months = num_years * 12;
            monthly_rate = interest_rate / 1200;
            total_interest = principal * pow((1 + monthly_rate), num_months) - principal;
            monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
            printf("Monthly payment: $%.2f\n", monthly_payment);
            printf("Total interest paid: $%.2f\n", total_interest);
            break;
        case 2:
            num_months = num_years * 26;
            monthly_rate = interest_rate / 2600;
            total_interest = principal * pow((1 + monthly_rate), num_months) - principal;
            monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
            printf("Bi-weekly payment: $%.2f\n", monthly_payment / 2);
            printf("Total interest paid: $%.2f\n", total_interest);
            break;
        case 3:
            num_months = num_years * 52;
            monthly_rate = interest_rate / 5200;
            total_interest = principal * pow((1 + monthly_rate), num_months) - principal;
            monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
            printf("Weekly payment: $%.2f\n", monthly_payment / 4);
            printf("Total interest paid: $%.2f\n", total_interest);
            break;
        default:
            printf("Invalid payment type selected.\n");
    }

    return 0;
}