//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

typedef struct {
    char *name;
    int (*func)(double, double);
} Operation;

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    if (b == 0) {
        printf("Error: Division by zero\n");
        exit(1);
    }
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double sqrt(double a) {
    return sqrt(a);
}

double sin(double a) {
    return sin(a);
}

double cos(double a) {
    return cos(a);
}

double tan(double a) {
    return tan(a);
}

double log(double a) {
    return log(a);
}

double ln(double a) {
    return log(a);
}

Operation operations[] = {
    {"+", add},
    {"-", subtract},
    {"*", multiply},
    {"/", divide},
    {"^", power},
    {"sqrt", sqrt},
    {"sin", sin},
    {"cos", cos},
    {"tan", tan},
    {"log", log},
    {"ln", ln},
    {NULL, NULL}
};

int main() {
    char input[100];
    double num1, num2, result = 0;
    int i, j;

    printf("Enter expression: ");
    fgets(input, sizeof(input), stdin);

    i = 0;
    while (input[i]!= '\n') {
        if (isalnum(input[i])) {
            num1 = atof(input + i);
            j = 0;
            while (operations[j].name!= NULL) {
                if (strcmp(operations[j].name, input + i) == 0) {
                    result = operations[j].func(num1, result);
                    i += strlen(input + i);
                    break;
                }
                j++;
            }
        }
        i++;
    }

    printf("Result: %.2f\n", result);

    return 0;
}