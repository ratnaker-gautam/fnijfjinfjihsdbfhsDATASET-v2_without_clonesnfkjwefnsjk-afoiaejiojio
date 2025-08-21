//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

typedef struct {
    char name[50];
    float income;
    float loan_amount;
    float interest_rate;
    int loan_term;
} applicant;

float calculate_monthly_payment(float loan_amount, float interest_rate, int loan_term) {
    return (loan_amount * (interest_rate / 12)) / (1 - pow(1 + (interest_rate / 12), -loan_term));
}

int main() {
    applicant candidate = {"John Doe", 0.0, 0.0, 0.06, 0};
    char temp[50];
    float temp_income;
    int temp_term;
    int i = 0;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter your name: ");
    fgets(candidate.name, sizeof(candidate.name), stdin);
    strtok(candidate.name, "\n");

    do {
        printf("\nEnter your monthly income: $");
        fscanf(stdin, "%f", &temp_income);
        candidate.income = temp_income;

        printf("Enter your loan amount: $");
        fscanf(stdin, "%f", &candidate.loan_amount);

        printf("Enter your interest rate (as a decimal): ");
        fscanf(stdin, "%s", temp);
        candidate.interest_rate = atof(strtok(temp, "%"));

        printf("Enter your loan term in years: ");
        fscanf(stdin, "%s", temp);
        temp_term = atoi(strtok(temp, " "));
        candidate.loan_term = temp_term * 12;

        printf("\nProcessing your application...\n");
        float monthly_payment = calculate_monthly_payment(candidate.loan_amount, candidate.interest_rate, candidate.loan_term);
        printf("Your monthly payment is: $%.2f\n", monthly_payment);

        printf("\nDo you want to calculate another mortgage? (y/n): ");
        fgets(temp, sizeof(temp), stdin);
        i = strcmp(temp, "y");
    } while (i != 0);

    printf("Thank you for using our Mortgage Calculator!");
    return 0;
}