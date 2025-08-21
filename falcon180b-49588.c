//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 100
#define PI 3.14159265358979323846

char input[MAX_LENGTH];
double stack[10];
int top = -1;

void push(double value) {
    if (top == 9) {
        printf("Error: Stack overflow\n");
        return;
    }
    top++;
    stack[top] = value;
}

double pop() {
    if (top == -1) {
        printf("Error: Stack underflow\n");
        return 0;
    }
    double value = stack[top];
    top--;
    return value;
}

double perform_operation(char operation, double a, double b) {
    double result;
    switch (operation) {
        case '+':
            result = a + b;
            break;
        case '-':
            result = a - b;
            break;
        case '*':
            result = a * b;
            break;
        case '/':
            if (b == 0) {
                printf("Error: Division by zero\n");
                return 0;
            }
            result = a / b;
            break;
        case '^':
            result = pow(a, b);
            break;
        default:
            printf("Error: Invalid operation\n");
            return 0;
    }
    return result;
}

int main() {
    printf("Enter an expression (e.g. '2 + 3 * 4'): ");
    fgets(input, MAX_LENGTH, stdin);
    char *token = strtok(input, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            push(atof(token));
        } else {
            double b = pop();
            double a = pop();
            char operation = token[0];
            push(perform_operation(operation, a, b));
        }
        token = strtok(NULL, " ");
    }
    double result = pop();
    printf("Result: %lf\n", result);
    return 0;
}