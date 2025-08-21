//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<math.h>

#define MAX_SIZE 1000

int main() {
    char input[MAX_SIZE];
    int i = 0;
    double num1, num2, result;
    char operation;

    while(1) {
        printf("Enter the expression: ");
        fgets(input, MAX_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0';

        if(input[0] == '\0') {
            printf("Empty expression!\n");
            continue;
        }

        for(i = 0; input[i]!= '\0'; i++) {
            if(!isdigit(input[i]) && input[i]!= '.' && input[i]!= '+' && input[i]!= '-' && input[i]!= '*' && input[i]!= '/' && input[i]!= '^') {
                printf("Invalid character found!\n");
                return 0;
            }
        }

        result = 0;
        num1 = atof(input);
        operation = input[strlen(input) - 1];

        switch(operation) {
            case '+':
                printf("Enter the second number: ");
                scanf("%lf", &num2);
                result = num1 + num2;
                break;
            case '-':
                printf("Enter the second number: ");
                scanf("%lf", &num2);
                result = num1 - num2;
                break;
            case '*':
                printf("Enter the second number: ");
                scanf("%lf", &num2);
                result = num1 * num2;
                break;
            case '/':
                printf("Enter the second number: ");
                scanf("%lf", &num2);
                if(num2 == 0) {
                    printf("Division by zero is not allowed!\n");
                    return 0;
                }
                result = num1 / num2;
                break;
            case '^':
                printf("Enter the second number: ");
                scanf("%lf", &num2);
                result = pow(num1, num2);
                break;
            default:
                printf("Invalid operation found!\n");
                return 0;
        }

        printf("Result: %.2lf\n", result);
    }

    return 0;
}