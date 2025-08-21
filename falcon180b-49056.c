//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int is_numeric(char* str) {
    int i = 0;
    while(str[i]) {
        if(!isdigit(str[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int is_valid_input(char* str) {
    if(strlen(str) == 0) {
        printf("Invalid input.\n");
        return 0;
    }
    return 1;
}

int main() {
    char input[100];
    printf("Welcome to the Paranoid Mortgage Calculator!\n");
    printf("Please enter the loan amount: ");
    fgets(input, 100, stdin);
    if(is_numeric(input) && is_valid_input(input)) {
        double loan_amount = atof(input);
        printf("Please enter the interest rate: ");
        fgets(input, 100, stdin);
        if(is_numeric(input) && is_valid_input(input)) {
            double interest_rate = atof(input);
            printf("Please enter the loan term in years: ");
            fgets(input, 100, stdin);
            if(is_numeric(input) && is_valid_input(input)) {
                int loan_term = atoi(input);
                double monthly_payment = (loan_amount * interest_rate / (1 - pow(1 + interest_rate, -loan_term))) / 12;
                printf("Your monthly payment is: $%.2f\n", monthly_payment);
            } else {
                printf("Invalid input.\n");
            }
        } else {
            printf("Invalid input.\n");
        }
    } else {
        printf("Invalid input.\n");
    }
    return 0;
}