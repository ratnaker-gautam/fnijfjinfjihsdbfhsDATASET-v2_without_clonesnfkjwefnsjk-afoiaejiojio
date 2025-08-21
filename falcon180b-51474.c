//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    char *name;
    int (*func)(int, int);
} operation;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b == 0) {
        printf("Error: Division by zero\n");
        return 0;
    }
    return a / b;
}

int power(int a, int b) {
    return pow(a, b);
}

int factorial(int a) {
    int result = 1;
    for (int i = 2; i <= a; i++) {
        result *= i;
    }
    return result;
}

int main() {
    char input[MAX_SIZE];
    char *token;
    int a, b, result;
    operation op[10] = {{"+", add}, {"-", subtract}, {"*", multiply}, {"/", divide}, {"^", power}, {"! ", factorial}};

    printf("Enter expression: ");
    fgets(input, MAX_SIZE, stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        for (int i = 0; i < 6; i++) {
            if (strcmp(token, op[i].name) == 0) {
                a = atoi(strtok(NULL, " "));
                b = atoi(strtok(NULL, " "));
                result = op[i].func(a, b);
                printf("%d %s %d = %d\n", a, token, b, result);
            }
        }
        token = strtok(NULL, " ");
    }

    return 0;
}