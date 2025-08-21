//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char operation;
    int num1,num2;
} Calculator;

Calculator calculate(char op1, int num1, char op2, int num2){
    Calculator calc;
    calc.operation = op1;
    calc.num1 = num1;
    calc.num2 = num2;
    return calc;
}

void printResult(Calculator calc){
    int result;
    switch(calc.operation){
        case '+':
            result = calc.num1 + calc.num2;
            printf("%d + %d = %d\n", calc.num1, calc.num2, result);
            break;
        case '-':
            result = calc.num1 - calc.num2;
            printf("%d - %d = %d\n", calc.num1, calc.num2, result);
            break;
        case '*':
            result = calc.num1 * calc.num2;
            printf("%d * %d = %d\n", calc.num1, calc.num2, result);
            break;
        case '/':
            if(calc.num2!= 0){
                result = calc.num1 / calc.num2;
                printf("%d / %d = %d\n", calc.num1, calc.num2, result);
            } else {
                printf("Cannot divide by zero!\n");
            }
            break;
        default:
            printf("Invalid operation!\n");
    }
}

int main(){
    Calculator calc1 = calculate('+', 10, '-', 20);
    printResult(calc1);
    return 0;
}