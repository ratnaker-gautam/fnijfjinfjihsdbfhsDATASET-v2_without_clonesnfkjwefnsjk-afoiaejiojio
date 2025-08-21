//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371

struct Person {
    char name[50];
    int age;
    float height;
    float weight;
};

struct Loan {
    float amount;
    float interest_rate;
    int term;
};

float calculate_mortgage(struct Loan loan, struct Person person) {
    float monthly_payment = (loan.amount * (loan.interest_rate / 1200)) / (1 - pow(1 + (loan.interest_rate / 1200), -loan.term));
    float monthly_payment_with_insurance = monthly_payment * (1 + (person.age / 100));
    return monthly_payment_with_insurance;
}

int main() {
    struct Person user;
    struct Loan loan;

    printf("Welcome to the Post-Apocalyptic Mortgage Calculator!\n");
    printf("Please enter your name: ");
    scanf("%s", user.name);
    printf("How old are you? ");
    scanf("%d", &user.age);
    printf("How tall are you? ");
    scanf("%f", &user.height);
    printf("How much do you weigh? ");
    scanf("%f", &user.weight);

    printf("\nNow let's calculate your mortgage.\n");
    printf("Enter the loan amount: ");
    scanf("%f", &loan.amount);
    printf("Enter the interest rate (in percentage): ");
    scanf("%f", &loan.interest_rate);
    printf("Enter the term (in months): ");
    scanf("%d", &loan.term);

    float mortgage = calculate_mortgage(loan, user);

    printf("\nYour mortgage payment will be $%.2f per month.\n", mortgage);

    return 0;
}