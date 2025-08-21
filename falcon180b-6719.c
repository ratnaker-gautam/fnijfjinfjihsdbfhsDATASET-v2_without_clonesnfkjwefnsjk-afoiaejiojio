//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

int main() {
    double principal, rate, term, payment, total_interest, monthly_interest, balance;
    int choice;

    // Initialize variables
    principal = 0;
    rate = 0;
    term = 0;
    payment = 0;
    total_interest = 0;
    monthly_interest = 0;
    balance = 0;

    // Get user input for principal, rate, and term
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &rate);

    printf("Enter loan term in years: ");
    scanf("%d", &term);

    // Calculate monthly interest rate
    monthly_interest = rate / 1200;

    // Calculate total interest
    total_interest = principal * (monthly_interest * term);

    // Calculate monthly payment
    payment = (principal * monthly_interest) / (1 - pow(1 + monthly_interest, -term));

    // Calculate balance after each payment
    balance = principal;

    // Display payment schedule
    printf("\nPayment Schedule:\n");
    for (int i = 1; i <= term; i++) {
        balance -= payment;
        printf("%d: %.2f\n", i, payment);
    }

    // Ask user if they want to save payment schedule to file
    printf("\nDo you want to save the payment schedule to a file? (y/n): ");
    char save_choice;
    scanf(" %c", &save_choice);

    if (save_choice == 'y' || save_choice == 'Y') {
        FILE *file;
        file = fopen("payment_schedule.txt", "w");

        if (file!= NULL) {
            fprintf(file, "Payment Schedule:\n");
            for (int i = 1; i <= term; i++) {
                balance -= payment;
                fprintf(file, "%d: %.2f\n", i, payment);
            }
            fclose(file);
            printf("\nPayment schedule saved to file.\n");
        } else {
            printf("\nError: could not save payment schedule to file.\n");
        }
    } else {
        printf("\nPayment schedule not saved.\n");
    }

    return 0;
}