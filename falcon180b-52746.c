//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_TERM 1000

int main()
{
    double principal, interest_rate, monthly_payment, term, monthly_interest_rate;
    int i, j;
    double sum = 0;

    //get user input for principal, interest rate, and term
    printf("Enter principal amount: $");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter term (in months): ");
    scanf("%d", &term);

    //calculate monthly interest rate
    monthly_interest_rate = interest_rate / 1200.0;

    //calculate monthly payment
    monthly_payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -term));

    //display mortgage details
    printf("\nMortgage Details:\n");
    printf("Principal: $%.2lf\n", principal);
    printf("Interest Rate: %.2lf%%\n", interest_rate * 100);
    printf("Term: %d months\n", term);
    printf("Monthly Payment: $%.2lf\n", monthly_payment);

    //display amortization schedule
    printf("\nAmortization Schedule:\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");

    for (i = 1; i <= term; i++)
    {
        double interest, principal_payment, balance;

        interest = monthly_payment * monthly_interest_rate;
        principal_payment = monthly_payment - interest;
        balance = principal - ((i - 1) * principal_payment);

        printf("%d\t$%.2lf\t$%.2lf\t$%.2lf\t$%.2lf\n", i, monthly_payment, interest, principal_payment, balance);

        sum += principal_payment;

        if (sum > MAX_TERM)
        {
            break;
        }
    }

    return 0;
}