//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LEN 100

void print_menu();
float calculate_mortgage(float principal, float interest_rate, int years, int payment_frequency);

int main() {
    char input[MAX_LEN];
    float principal, interest_rate, years, monthly_payment;
    int payment_frequency;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    print_menu();

    while (1) {
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the loan amount: ");
                scanf("%f", &principal);
                break;
            case 2:
                printf("Enter the annual interest rate: ");
                scanf("%f", &interest_rate);
                break;
            case 3:
                printf("Enter the loan term in years: ");
                scanf("%f", &years);
                break;
            case 4:
                printf("Enter the payment frequency per year (1 for monthly, 12 for yearly): ");
                scanf("%d", &payment_frequency);
                break;
            case 5:
                if (principal > 0 && interest_rate > 0 && years > 0 && payment_frequency > 0) {
                    monthly_payment = calculate_mortgage(principal, interest_rate, (int)years, payment_frequency);
                    printf("Monthly payment: $%.2f\n", monthly_payment);
                } else {
                    printf("Invalid input. Please enter valid values.\n");
                }
                break;
            case 6:
                printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please choose a valid option.\n");
                print_menu();
        }
    }

    return 0;
}

void print_menu() {
    printf("\nMortgage Calculator Menu:\n");
    printf("1. Enter loan amount\n");
    printf("2. Enter annual interest rate\n");
    printf("3. Enter loan term in years\n");
    printf("4. Enter payment frequency per year\n");
    printf("5. Calculate mortgage payment\n");
    printf("6. Exit\n");
}

float calculate_mortgage(float principal, float interest_rate, int years, int payment_frequency) {
    float monthly_interest_rate, monthly_payment, total_payment, number_of_payments;

    monthly_interest_rate = interest_rate / 12.0;
    number_of_payments = (float)pow(1 + monthly_interest_rate, payment_frequency * years) / (1 + monthly_interest_rate) - 1;
    total_payment = principal * number_of_payments;
    monthly_payment = total_payment / number_of_payments;

    return monthly_payment;
}