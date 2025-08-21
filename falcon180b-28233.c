//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 1000
#define MAX_NUM 1000000

int is_numeric(char *str);
int is_valid_input(char *str);
int get_float_input(char *prompt, float *val);
int get_int_input(char *prompt, int *val);
float calculate_monthly_payment(float principal, float rate, int term);
float calculate_total_cost(float monthly_payment, int term);

int main() {
    char input[MAX_LEN];
    float principal, rate, down_payment, monthly_payment, total_cost;
    int term;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount of the mortgage: ");
    get_float_input("Principal", &principal);

    printf("Please enter the interest rate of the mortgage: ");
    get_float_input("Interest Rate", &rate);

    printf("Please enter the down payment amount: ");
    get_float_input("Down Payment", &down_payment);

    printf("Please enter the term of the mortgage in years: ");
    get_int_input("Term", &term);

    monthly_payment = calculate_monthly_payment(principal, rate, term);
    printf("Your monthly payment will be: $%.2f\n", monthly_payment);

    total_cost = calculate_total_cost(monthly_payment, term);
    printf("The total cost of the mortgage will be: $%.2f\n", total_cost);

    return 0;
}

int is_numeric(char *str) {
    int i;

    for (i = 0; str[i]!= '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }

    return 1;
}

int is_valid_input(char *str) {
    int len;

    len = strlen(str);

    if (len == 0 || len > MAX_LEN) {
        printf("Invalid input.\n");
        return 0;
    }

    if (is_numeric(str)) {
        return 1;
    }

    printf("Invalid input.\n");
    return 0;
}

int get_float_input(char *prompt, float *val) {
    char input[MAX_LEN];
    int valid;

    printf("%s: ", prompt);
    fgets(input, MAX_LEN, stdin);

    valid = is_valid_input(input);

    if (valid) {
        *val = atof(input);
    }

    return valid;
}

int get_int_input(char *prompt, int *val) {
    char input[MAX_LEN];
    int valid;

    printf("%s: ", prompt);
    fgets(input, MAX_LEN, stdin);

    valid = is_valid_input(input);

    if (valid) {
        *val = atoi(input);
    }

    return valid;
}

float calculate_monthly_payment(float principal, float rate, int term) {
    float monthly_rate, monthly_payment;

    monthly_rate = rate / 12;
    monthly_payment = principal * monthly_rate * pow(1 + monthly_rate, term) / (1 - pow(1 + monthly_rate, term));

    return monthly_payment;
}

float calculate_total_cost(float monthly_payment, int term) {
    float total_cost;

    total_cost = monthly_payment * term;

    return total_cost;
}