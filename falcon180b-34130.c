//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure for the calculator
struct Calculator {
    double num1, num2;
    char operator;
};

// Define a function to perform the calculation
void calculate(struct Calculator *calc) {
    switch(calc->operator) {
        case '+':
            calc->num1 += calc->num2;
            break;
        case '-':
            calc->num1 -= calc->num2;
            break;
        case '*':
            calc->num1 *= calc->num2;
            break;
        case '/':
            if(calc->num2 == 0) {
                printf("Error: Division by zero.\n");
                exit(1);
            }
            calc->num1 /= calc->num2;
            break;
        case '^':
            calc->num1 = pow(calc->num1, calc->num2);
            break;
        case's':
            calc->num1 = sin(calc->num1);
            break;
        case 'c':
            calc->num1 = cos(calc->num1);
            break;
        case 't':
            calc->num1 = tan(calc->num1);
            break;
        default:
            printf("Invalid operator.\n");
            exit(1);
    }
}

// Define a function to print the current state of the calculator
void print_state(struct Calculator *calc) {
    printf("Current state:\n");
    printf("Number 1: %lf\n", calc->num1);
    printf("Number 2: %lf\n", calc->num2);
    printf("Operator: %c\n", calc->operator);
}

// Define a function to get user input
void get_input(struct Calculator *calc) {
    printf("Enter number 1: ");
    scanf("%lf", &calc->num1);
    printf("Enter operator: ");
    scanf(" %c", &calc->operator);
    printf("Enter number 2: ");
    scanf("%lf", &calc->num2);
}

// Define a function to run the calculator
int main() {
    struct Calculator calc;
    char choice;
    do {
        printf("Choose an option:\n");
        printf("1. Perform calculation\n");
        printf("2. Print state\n");
        printf("3. Exit\n");
        scanf("%c", &choice);
        switch(choice) {
            case '1':
                get_input(&calc);
                calculate(&calc);
                printf("Result: %lf\n", calc.num1);
                break;
            case '2':
                print_state(&calc);
                break;
            case '3':
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= '3');
    return 0;
}