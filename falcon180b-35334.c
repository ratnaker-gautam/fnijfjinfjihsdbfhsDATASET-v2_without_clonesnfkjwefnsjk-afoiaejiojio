//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main() {
    char input[100];
    int len, i, j, res;
    double num1, num2, result;
    char operator;

    printf("Welcome to the C Scientific Calculator!\n\n");
    printf("Enter your expression in the format 'number operator number' (e.g. 5 + 3)\n");

    while(1) {
        fgets(input, 100, stdin);
        len = strlen(input);

        if(len == 1 && input[0] == 'q') {
            printf("Exiting...\n");
            break;
        }

        for(i=0; i<len; i++) {
            if(!isdigit(input[i]) && input[i]!= '.' && input[i]!= '+' && input[i]!= '-' && input[i]!= '*' && input[i]!= '/' && input[i]!= '^') {
                printf("Invalid input. Please enter a valid expression.\n");
                continue;
            }
        }

        num1 = atof(input);

        if(len > 2 && input[2] == '+') {
            operator = '+';
            num2 = atof(input+3);
        }
        else if(len > 2 && input[2] == '-') {
            operator = '-';
            num2 = atof(input+3);
        }
        else if(len > 2 && input[2] == '*') {
            operator = '*';
            num2 = atof(input+3);
        }
        else if(len > 2 && input[2] == '/') {
            operator = '/';
            num2 = atof(input+3);
        }
        else {
            printf("Invalid input. Please enter a valid expression.\n");
            continue;
        }

        switch(operator) {
            case '+':
                result = num1 + num2;
                break;
            case '-':
                result = num1 - num2;
                break;
            case '*':
                result = num1 * num2;
                break;
            case '/':
                if(num2 == 0) {
                    printf("Error: Division by zero.\n");
                    continue;
                }
                result = num1 / num2;
                break;
            case '^':
                result = pow(num1, num2);
                break;
            default:
                printf("Invalid operator. Please enter a valid expression.\n");
                continue;
        }

        printf("Result: %.2f\n", result);
    }

    return 0;
}