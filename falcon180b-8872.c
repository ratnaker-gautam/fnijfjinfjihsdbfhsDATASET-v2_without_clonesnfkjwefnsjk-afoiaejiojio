//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_LEN 100

int main() {
    char input[MAX_LEN];
    double num1, num2;
    char operation;

    printf("Enter an expression in the format 'number operator number'\n");
    fgets(input, MAX_LEN, stdin);

    int i = 0;
    while (input[i]!= '\0') {
        if (isdigit(input[i])) {
            num1 = atof(&input[i]);
            i += strlen(&input[i]);
            while (isdigit(input[i])) {
                i++;
            }
            if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/') {
                operation = input[i];
                i++;
                while (isdigit(input[i])) {
                    i++;
                }
                num2 = atof(&input[i]);
                switch (operation) {
                    case '+':
                        printf("%.2f + %.2f = %.2f\n", num1, num2, num1 + num2);
                        break;
                    case '-':
                        printf("%.2f - %.2f = %.2f\n", num1, num2, num1 - num2);
                        break;
                    case '*':
                        printf("%.2f * %.2f = %.2f\n", num1, num2, num1 * num2);
                        break;
                    case '/':
                        if (num2 == 0) {
                            printf("Error: Division by zero\n");
                        } else {
                            printf("%.2f / %.2f = %.2f\n", num1, num2, num1 / num2);
                        }
                        break;
                }
            } else {
                printf("Invalid input\n");
            }
        } else {
            printf("Invalid input\n");
        }
    }

    return 0;
}