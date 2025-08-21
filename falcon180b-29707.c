//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100
#define PI 3.14159265358979323846

char input[MAX_SIZE];
char operation = '\0';
double num1, num2, result = 0;
int flag = 0;

void clearInput() {
    strcpy(input, "");
    result = 0;
    flag = 0;
}

void clearOperation() {
    operation = '\0';
}

void pushNumber(double n) {
    if (flag) {
        result += n;
    } else {
        result = n;
        flag = 1;
    }
}

void pushOperation(char op) {
    operation = op;
}

double popResult() {
    double res = result;
    clearInput();
    clearOperation();
    return res;
}

int isOperation(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '^':
            return 1;
        default:
            return 0;
    }
}

int isNumber(char c) {
    if (isdigit(c))
        return 1;
    else if (c == '.')
        return 1;
    else
        return 0;
}

int main() {
    printf("Enter a mathematical expression:\n");
    fgets(input, MAX_SIZE, stdin);

    int i = 0;
    while (input[i]) {
        if (isOperation(input[i])) {
            pushOperation(input[i]);
        } else if (isNumber(input[i])) {
            pushNumber(atoi(input[i]));
        } else if (input[i] == '(') {
            // do nothing
        } else if (input[i] == ')') {
            while (operation!= '(') {
                pushOperation(operation);
                operation = '\0';
            }
            operation = '\0';
        } else {
            printf("Invalid input\n");
            return 0;
        }
        i++;
    }

    double res = popResult();
    printf("Result: %lf\n", res);

    return 0;
}