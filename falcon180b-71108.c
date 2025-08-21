//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TERM 30
#define MAX_RATE 100

typedef struct {
    char name[MAX_TERM];
    int term;
    double rate;
} Mortgage;

Mortgage mortgage;

void initialize() {
    strcpy(mortgage.name, "Surrealist");
    mortgage.term = 30;
    mortgage.rate = 4.5;
}

void set_name(char *name) {
    strcpy(mortgage.name, name);
}

void set_term(int term) {
    mortgage.term = term;
}

void set_rate(double rate) {
    mortgage.rate = rate;
}

double get_payment(double principal) {
    double payment;
    payment = (principal * (pow((1 + mortgage.rate / 12), 12 * mortgage.term))) / (1 - pow(1 + (mortgage.rate / 12), -12 * mortgage.term));
    return payment;
}

int main() {
    initialize();
    printf("Welcome to the Surrealist Mortgage Calculator!\n");
    printf("Enter the principal amount: $");
    double principal;
    scanf("%lf", &principal);
    printf("Monthly payment: $%.2f\n", get_payment(principal));
    return 0;
}