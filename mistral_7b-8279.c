//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct { float principal, interest_rate, years, monthly_payment; } mortgage;

// Define a function to calculate monthly mortgage payment using given inputs
float mortgage_payment(mortgage m)
{
    float power, r, p, n;
    p = m.principal;
    r = m.interest_rate / 12.0 / 100;
    n = m.years * 12;

    power = pow(1 + r, n);
    m.monthly_payment = p * r * power / (power - 1);
    return m.monthly_payment;
}

// Define a function to get user inputs for mortgage calculation
void get_inputs(mortgage *m)
{
    char temp[100];
    printf("\nEnter Principal Amount: ");
    scanf("%s", temp);
    m->principal = atof(temp);

    printf("\nEnter Annual Interest Rate: ");
    scanf("%s", temp);
    m->interest_rate = atof(temp);

    printf("\nEnter Number of Years: ");
    scanf("%s", temp);
    m->years = atof(temp);
}

// Define a function to display the mortgage details
void display_mortgage(mortgage m)
{
    printf("\n\nMORTGAGE DETAILS:\n");
    printf("----------------------------------------\n");
    printf("| Principal Amount: %.2f          |\n", m.principal);
    printf("| Annual Interest Rate: %.2f%%      |\n", m.interest_rate);
    printf("| Number of Years: %.2f             |\n", m.years);
    printf("| Monthly Payment: %.2f            |\n", m.monthly_payment);
    printf("----------------------------------------\n");
}

int main()
{
    mortgage my_mortgage;

    get_inputs(&my_mortgage);
    mortgage_payment(my_mortgage);
    display_mortgage(my_mortgage);

    return 0;
}