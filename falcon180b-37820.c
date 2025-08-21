//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_MORTGAGE_DURATION 30
#define MAX_MORTGAGE_AMOUNT 1000000
#define MAX_INTEREST_RATE 25
#define MAX_MONTHLY_PAYMENT_AMOUNT 10000
#define MAX_MONTHLY_PAYMENT_DURATION 30


typedef struct {
    char name[50];
    double mortgage_amount;
    int mortgage_duration;
    double interest_rate;
    int monthly_payment_amount;
    int monthly_payment_duration;
} mortgage_t;


void mortgage_calculator() {
    
    mortgage_t mortgage;
    
    printf("Welcome to the Mortgage Calculator!\n");
    
    printf("Please enter your name: ");
    scanf("%s", mortgage.name);
    
    printf("Please enter the mortgage amount: ");
    scanf("%lf", &mortgage.mortgage_amount);
    
    printf("Please enter the mortgage duration (in years): ");
    scanf("%d", &mortgage.mortgage_duration);
    
    printf("Please enter the interest rate (%): ");
    scanf("%lf", &mortgage.interest_rate);
    
    mortgage.monthly_payment_amount = mortgage.mortgage_amount * (mortgage.interest_rate / 1200) * pow(1 + (mortgage.interest_rate / 1200), mortgage.mortgage_duration * 12);
    
    printf("Your monthly payment amount is: $%.2f\n", mortgage.monthly_payment_amount);
    
    printf("Please enter the monthly payment duration (in years): ");
    scanf("%d", &mortgage.monthly_payment_duration);
    
    printf("Your total payment amount is: $%.2f\n", mortgage.monthly_payment_amount * mortgage.monthly_payment_duration * 12);
    
    printf("Thank you for using the Mortgage Calculator, %s!\n", mortgage.name);
    
}


int main() {
    
    mortgage_calculator();
    
    return 0;
    
}