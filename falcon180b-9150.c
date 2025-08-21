//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

typedef struct {
    char *name;
    int (*function)(int, int);
} Function;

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

int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    Function functions[] = {{"+", add}, {"-", subtract}, {"*", multiply}, {"/", divide}, {"^", power}, {"!", factorial}};
    int num_functions = sizeof(functions) / sizeof(Function);

    char input[100];
    while (1) {
        printf("Enter expression: ");
        fgets(input, sizeof(input), stdin);

        char *token = strtok(input, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_functions; i++) {
                if (strcmp(functions[i].name, token) == 0) {
                    int num_args = 0;
                    char *args[10];
                    while (1) {
                        if (num_args >= 10) {
                            printf("Too many arguments\n");
                            return 1;
                        }
                        char *arg_token = strtok(NULL, " ");
                        if (arg_token == NULL) {
                            break;
                        }
                        args[num_args++] = arg_token;
                    }
                    int result = functions[i].function(num_args, args);
                    printf("%d\n", result);
                    break;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    return 0;
}