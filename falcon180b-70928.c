//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main() {
    char input[100];
    char *token;
    double num1, num2;
    int choice;
    double result = 0;
    int i = 0;

    printf("Enter expression: ");
    fgets(input, 100, stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            num1 = atof(token);
        }
        else if (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/' || token[0] == '^' || token[0] =='s' || token[0] == 'c' || token[0] == 't' || token[0] == 'l' || token[0] == 'f' || token[0] == 'd' || token[0] == 'p') {
            switch (token[0]) {
                case '+':
                    result += num1;
                    break;
                case '-':
                    result -= num1;
                    break;
                case '*':
                    result *= num1;
                    break;
                case '/':
                    result /= num1;
                    break;
                case '^':
                    result = pow(result, num1);
                    break;
                case's':
                    result = sin(result);
                    break;
                case 'c':
                    result = cos(result);
                    break;
                case 't':
                    result = tan(result);
                    break;
                case 'l':
                    result = log(result);
                    break;
                case 'f':
                    result = floor(result);
                    break;
                case 'd':
                    result = ceil(result);
                    break;
                case 'p':
                    printf("Result: %lf\n", result);
                    exit(0);
            }
        }
        else {
            printf("Invalid input!\n");
            exit(0);
        }
        token = strtok(NULL, " ");
    }

    return 0;
}