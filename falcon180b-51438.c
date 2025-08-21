//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define RATE 0.05
#define MAX_YEARS 30
#define MAX_ATTEMPTS 10

int main() {
    int attempts = 0;
    double principal, rate = RATE, payment = 0, interest = 0, years = 0;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Get user input for principal, interest rate, and number of years
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &rate);

    printf("Enter the number of years: ");
    scanf("%d", &years);

    // Validate user input
    while (principal <= 0 || rate < 0 || years <= 0 || years > MAX_YEARS) {
        printf("Invalid input. Please try again.\n");
        printf("Enter the principal amount: ");
        scanf("%lf", &principal);

        printf("Enter the interest rate: ");
        scanf("%lf", &rate);

        printf("Enter the number of years: ");
        scanf("%d", &years);

        attempts++;
        if (attempts == MAX_ATTEMPTS) {
            printf("Too many attempts. Exiting program.\n");
            return 1;
        }
    }

    // Calculate the monthly payment
    payment = (principal * rate) / (1 - pow(1 + rate, -years * 12));

    // Calculate the total interest paid over the life of the loan
    interest = payment * years * 12 - principal;

    // Display the results
    printf("\nMonthly Payment: $%.2lf\n", payment);
    printf("Total Interest Paid: $%.2lf\n", interest);

    return 0;
}