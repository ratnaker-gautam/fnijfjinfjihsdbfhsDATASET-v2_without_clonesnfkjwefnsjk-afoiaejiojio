//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define INTEREST_RATE 0.05
#define MAX_HOUSE_SIZE 10000

typedef struct {
    float salary;
    int house_size;
    int loan_term;
} professor;

void calculate_mortgage(professor *prof);
float calculate_mortgage_payment(float loan_amount, float interest_rate, int loan_term);

int main(int argc, char *argv[]) {
    professor prof;

    printf("Welcome to the Hogwarts Mortgage Calculator!\n");

    printf("Enter your annual salary: ");
    scanf("%f", &prof.salary);

    printf("Enter the size of your house (in square feet): ");
    scanf("%d", &prof.house_size);

    if (prof.house_size > MAX_HOUSE_SIZE) {
        printf("Error: Your house is too big for Hogwarts!\n");
        return 1;
    }

    printf("Enter the loan term (in years): ");
    scanf("%d", &prof.loan_term);

    calculate_mortgage(&prof);

    printf("\nMonthly Mortgage Payment: %.2f Galleons\n", calculate_mortgage_payment(prof.salary * 12, prof.house_size * 3000.0 / 1200.0, prof.loan_term) / 12);

    return 0;
}

void calculate_mortgage(professor *prof) {
    float loan_amount = prof->salary * prof->house_size * INTEREST_RATE / 1200.0;
    printf("Loan Amount: %.2f Galleons\n", loan_amount);

    calculate_mortgage_payment(loan_amount, INTEREST_RATE, prof->loan_term);
}

float calculate_mortgage_payment(float loan_amount, float interest_rate, int loan_term) {
    float monthly_interest_rate = interest_rate / 12.0;
    int num_payments = loan_term * 12;

    float mortgage_payment = loan_amount * (monthly_interest_rate * pow(1 + monthly_interest_rate, num_payments)) / (pow(1 + monthly_interest_rate, num_payments) - 1);

    return mortgage_payment;
}