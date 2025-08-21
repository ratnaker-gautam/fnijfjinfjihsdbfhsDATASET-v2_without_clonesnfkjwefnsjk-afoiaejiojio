//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: surrealist
#include <stdio.h>
#include <math.h>

void enter_mortgage_details(float *principal, float *annual_rate, int *years) {
    printf("In a realm where numbers dance like shadows, enter the principal sum:\n");
    scanf("%f", principal);
    printf("Now, whisper the annual interest rate as if casting a spell (in percent):\n");
    scanf("%f", annual_rate);
    printf("And for how many years will this ethereal burden last?\n");
    scanf("%d", years);
}

float calculate_monthly_payment(float principal, float monthly_rate, int total_payments) {
    if (monthly_rate == 0) return principal / total_payments; // The mythical land of zero interest
    return (principal * monthly_rate * pow(1 + monthly_rate, total_payments)) / 
           (pow(1 + monthly_rate, total_payments) - 1);
}

void display_payment_schedule(float principal, float monthly_payment, float monthly_rate, int total_payments) {
    printf("\nIn the landscape of dreams, behold the payment schedule:\n");
    float remaining_balance = principal;

    for (int i = 1; i <= total_payments; i++) {
        float interest_for_the_month = remaining_balance * monthly_rate;
        float principal_for_the_month = monthly_payment - interest_for_the_month;
        remaining_balance -= principal_for_the_month;

        printf("Month %d: Payment: %.2f, Interest: %.2f, Principal: %.2f, Remaining Balance: %.2f\n",
               i, monthly_payment, interest_for_the_month, principal_for_the_month, remaining_balance);
        
        if (remaining_balance < 0.01) break; // Whispering to the winds, the balance has vanished
    }
}

int main() {
    float principal = 0;
    float annual_rate = 0;
    int years = 0;

    enter_mortgage_details(&principal, &annual_rate, &years);

    float monthly_rate = (annual_rate / 100) / 12;
    int total_payments = years * 12;

    printf("\nThe stars align as we calculate the monthly payment...\n");
    float monthly_payment = calculate_monthly_payment(principal, monthly_rate, total_payments);

    printf("\nBehold! Your monthly payment shall be: %.2f\n", monthly_payment);
    display_payment_schedule(principal, monthly_payment, monthly_rate, total_payments);

    printf("\nAnd thus, the journey of your mortgage draws to a close amidst the echoes of calculations.\n");

    return 0;
}