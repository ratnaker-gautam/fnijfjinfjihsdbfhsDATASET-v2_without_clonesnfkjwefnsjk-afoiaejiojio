//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
// Scientific Calculator Implementation
#include <stdio.h>
#include <math.h>

// Define the calculator options
#define OPT_ADD 1
#define OPT_SUB 2
#define OPT_MUL 3
#define OPT_DIV 4
#define OPT_POW 5
#define OPT_SQRT 6
#define OPT_SIN 7
#define OPT_COS 8
#define OPT_TAN 9
#define OPT_ASIN 10
#define OPT_ACOS 11
#define OPT_ATAN 12
#define OPT_LN 13
#define OPT_LOG 14
#define OPT_EXP 15

// Define the calculator variables
double num1, num2, result;
int option;

// Define the calculator functions
void init() {
    num1 = 0;
    num2 = 0;
    option = 0;
}

void read_input() {
    printf("Enter the first number: ");
    scanf("%lf", &num1);
    printf("Enter the second number: ");
    scanf("%lf", &num2);
    printf("Enter the calculator option (1-15): ");
    scanf("%d", &option);
}

void calculate() {
    switch (option) {
        case OPT_ADD:
            result = num1 + num2;
            break;
        case OPT_SUB:
            result = num1 - num2;
            break;
        case OPT_MUL:
            result = num1 * num2;
            break;
        case OPT_DIV:
            result = num1 / num2;
            break;
        case OPT_POW:
            result = pow(num1, num2);
            break;
        case OPT_SQRT:
            result = sqrt(num1);
            break;
        case OPT_SIN:
            result = sin(num1);
            break;
        case OPT_COS:
            result = cos(num1);
            break;
        case OPT_TAN:
            result = tan(num1);
            break;
        case OPT_ASIN:
            result = asin(num1);
            break;
        case OPT_ACOS:
            result = acos(num1);
            break;
        case OPT_ATAN:
            result = atan(num1);
            break;
        case OPT_LN:
            result = log(num1);
            break;
        case OPT_LOG:
            result = log10(num1);
            break;
        case OPT_EXP:
            result = exp(num1);
            break;
    }
}

void display_result() {
    printf("Result: %lf\n", result);
}

int main() {
    init();
    read_input();
    calculate();
    display_result();
    return 0;
}