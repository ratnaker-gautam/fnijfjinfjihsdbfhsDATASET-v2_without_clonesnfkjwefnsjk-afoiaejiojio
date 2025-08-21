//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

int main() {
    char input[100];
    double num1, num2;
    char operator;
    int flag = 0;

    printf("Enter expression: ");
    scanf("%[^\n]", input);

    for(int i=0; input[i]!='\0'; i++) {
        if(isdigit(input[i])) {
            flag = 1;
        } else if(input[i]=='+' || input[i]=='-' || input[i]=='*' || input[i]=='/' || input[i]=='^') {
            operator = input[i];
        } else if(input[i]=='=') {
            switch(operator) {
                case '+':
                    num1 += num2;
                    break;
                case '-':
                    num1 -= num2;
                    break;
                case '*':
                    num1 *= num2;
                    break;
                case '/':
                    num1 /= num2;
                    break;
                case '^':
                    num1 = pow(num1, num2);
                    break;
            }
            flag = 0;
        } else if(input[i]==' ') {
            flag = 0;
        }
    }

    if(flag) {
        printf("Invalid expression\n");
    } else {
        printf("Result: %.2lf\n", num1);
    }

    return 0;
}