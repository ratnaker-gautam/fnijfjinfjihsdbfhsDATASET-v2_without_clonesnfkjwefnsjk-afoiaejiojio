//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SIZE 100
#define PI 3.14159265358979323846

char input[MAX_SIZE];
double stack[MAX_SIZE];
int top;

void push(double value) {
    if (top >= MAX_SIZE) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack[++top] = value;
}

double pop() {
    if (top <= 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    return stack[top--];
}

double perform_operation(char operation, double num1, double num2) {
    switch (operation) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 == 0) {
                printf("Division by zero\n");
                exit(1);
            }
            return num1 / num2;
        case '^':
            return pow(num1, num2);
        case's':
            return sin(num1);
        case 'c':
            return cos(num1);
        case 't':
            return tan(num1);
        case 'l':
            return log(num1);
        case 'r':
            return sqrt(num1);
        default:
            printf("Invalid operation\n");
            exit(1);
    }
}

int main() {
    int i;
    char ch;
    printf("Enter an expression: ");
    fgets(input, MAX_SIZE, stdin);
    for (i = 0; i < strlen(input); i++) {
        ch = toupper(input[i]);
        if (isdigit(ch)) {
            push(ch - '0');
        } else if (ch == '.' || ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^' || ch =='s' || ch == 'c' || ch == 't' || ch == 'l' || ch == 'r') {
            push(ch);
        } else {
            printf("Invalid character\n");
            exit(1);
        }
    }
    printf("Expression: ");
    for (i = 0; i < strlen(input); i++) {
        printf("%c", input[i]);
    }
    printf("\nResult: %lf\n", perform_operation('+', pop(), pop()));
    return 0;
}