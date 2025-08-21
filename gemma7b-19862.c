//Gemma-7B DATASET v1.0 Category: Arithmetic ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int num1;
    int num2;
    char operator;
} Calculator;

void calculate(Calculator *calc) {
    switch (calc->operator) {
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
            if (calc->num2 == 0) {
                printf("Error: Cannot divide by zero\n");
                return;
            }
            calc->num1 /= calc->num2;
            break;
    }
    printf("The result is: %d\n", calc->num1);
}

int main() {
    Calculator calc;
    calc.num1 = 10;
    calc.num2 = 5;
    calc.operator = '+';
    calculate(&calc);

    calc.num1 = 12;
    calc.num2 = 2;
    calc.operator = '-';
    calculate(&calc);

    calc.num1 = 8;
    calc.num2 = 4;
    calc.operator = '*';
    calculate(&calc);

    calc.num1 = 16;
    calc.num2 = 0;
    calc.operator = '/';
    calculate(&calc);

    return 0;
}