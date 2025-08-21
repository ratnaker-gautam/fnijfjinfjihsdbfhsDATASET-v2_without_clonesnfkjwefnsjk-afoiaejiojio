//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12
#define MIN_PAYMENT_PERIOD 1
#define MAX_PAYMENT_PERIOD 30
#define MIN_INTEREST_RATE 1
#define MAX_INTEREST_RATE 15
#define MIN_PRINCIPAL 1000
#define MAX_PRINCIPAL 1000000

typedef struct {
    double principal;
    int payment_period;
    double annual_interest_rate;
} mortgage;

void print_menu() {
    printf("--- Mortgage Calculator ---\n");
    printf("1. Enter Mortgage Details\n");
    printf("2. Calculate Monthly Payment\n");
    printf("3. Calculate Total Payment\n");
    printf("4. Print Mortgage Details\n");
    printf("5. Exit\n");
}

int main() {
    mortgage my_mortgage;
    int choice = 0;

    while (choice != 5) {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Principal: ");
                scanf("%lf", &my_mortgage.principal);
                printf("Enter Payment Period (years): ");
                scanf("%d", &my_mortgage.payment_period);
                printf("Enter Annual Interest Rate (as decimal): ");
                scanf("%lf", &my_mortgage.annual_interest_rate);
                break;

            case 2: {
                double monthly_interest_rate = my_mortgage.annual_interest_rate / MONTHS_PER_YEAR;
                double monthly_payment = pow(1 + monthly_interest_rate, my_mortgage.payment_period * MONTHS_PER_YEAR) * my_mortgage.principal * monthly_interest_rate / (pow(1 + monthly_interest_rate, my_mortgage.payment_period * MONTHS_PER_YEAR) - 1);
                printf("Monthly Payment: %.2lf\n", monthly_payment);
                break;
            }

            case 3: {
                double monthly_interest_rate = my_mortgage.annual_interest_rate / MONTHS_PER_YEAR;
                double total_payment = my_mortgage.principal * pow(1 + monthly_interest_rate, my_mortgage.payment_period * MONTHS_PER_YEAR) / (pow(1 + monthly_interest_rate, my_mortgage.payment_period * MONTHS_PER_YEAR) - 1);
                printf("Total Payment: %.2lf\n", total_payment);
                break;
            }

            case 4:
                printf("Principal: %.2lf\n", my_mortgage.principal);
                printf("Payment Period: %d years\n", my_mortgage.payment_period);
                printf("Annual Interest Rate: %.2lf%%\n", my_mortgage.annual_interest_rate * 100);
                break;
        }
    }

    return 0;
}