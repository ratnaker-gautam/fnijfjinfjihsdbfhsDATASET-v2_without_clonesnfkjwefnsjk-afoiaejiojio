//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 3

typedef struct {
    double principal;
    double annual_interest_rate;
    int years;
    double monthly_payment;
} MortgageParams;

void *calculateMonthlyPayment(void *params) {
    MortgageParams *mortgage_params = (MortgageParams *)params;
    double monthly_interest_rate = mortgage_params->annual_interest_rate / 100 / 12;
    int total_months = mortgage_params->years * 12;

    if (monthly_interest_rate > 0) {
        mortgage_params->monthly_payment = (mortgage_params->principal *
            monthly_interest_rate * pow((1 + monthly_interest_rate), total_months)) /
            (pow((1 + monthly_interest_rate), total_months) - 1);
    } else {
        mortgage_params->monthly_payment = mortgage_params->principal / total_months;
    }

    pthread_exit(NULL);
}

void *calculateTotalPayment(void *params) {
    MortgageParams *mortgage_params = (MortgageParams *)params;
    double total_payment = mortgage_params->monthly_payment * mortgage_params->years * 12;
    printf("Total payment over %d years: $%.2f\n", mortgage_params->years, total_payment);
    pthread_exit(NULL);
}

void *calculateTotalInterest(void *params) {
    MortgageParams *mortgage_params = (MortgageParams *)params;
    double total_interest = (mortgage_params->monthly_payment * mortgage_params->years * 12) - mortgage_params->principal;
    printf("Total interest over %d years: $%.2f\n", mortgage_params->years, total_interest);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    MortgageParams mortgage_params;
    int rc;
    
    printf("Enter principal loan amount: ");
    scanf("%lf", &mortgage_params.principal);
    
    printf("Enter annual interest rate (%%): ");
    scanf("%lf", &mortgage_params.annual_interest_rate);
    
    printf("Enter number of years to pay off the loan: ");
    scanf("%d", &mortgage_params.years);
    
    // Create thread to calculate monthly payment
    rc = pthread_create(&threads[0], NULL, calculateMonthlyPayment, (void *)&mortgage_params);
    if (rc) {
        fprintf(stderr, "Error - pthread_create() return code: %d\n", rc);
        return EXIT_FAILURE;
    }
    
    // Wait for the monthly payment thread to finish
    pthread_join(threads[0], NULL);
    printf("Monthly payment: $%.2f\n", mortgage_params.monthly_payment);
    
    // Create thread to calculate total payment
    rc = pthread_create(&threads[1], NULL, calculateTotalPayment, (void *)&mortgage_params);
    if (rc) {
        fprintf(stderr, "Error - pthread_create() return code: %d\n", rc);
        return EXIT_FAILURE;
    }
    
    // Create thread to calculate total interest
    rc = pthread_create(&threads[2], NULL, calculateTotalInterest, (void *)&mortgage_params);
    if (rc) {
        fprintf(stderr, "Error - pthread_create() return code: %d\n", rc);
        return EXIT_FAILURE;
    }
    
    // Wait for total payment and total interest threads to finish
    pthread_join(threads[1], NULL);
    pthread_join(threads[2], NULL);
    
    return EXIT_SUCCESS;
}