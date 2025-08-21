//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 100

char input[MAX_INPUT_SIZE];
char output[MAX_OUTPUT_SIZE];

int main() {
    char input_buffer[MAX_INPUT_SIZE];
    char output_buffer[MAX_OUTPUT_SIZE];
    char *token;
    int i, j;
    double num1, num2, result;
    char operation;

    printf("Welcome to the C Scientific Calculator!\n");
    printf("Enter an expression in the format 'num1 operator num2' or 'num1' for a single number.\n");

    while (fgets(input_buffer, MAX_INPUT_SIZE, stdin)!= NULL) {
        strcpy(input, input_buffer);
        strcat(input, " ");

        token = strtok(input, " ");
        if (token == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        num1 = strtod(token, NULL);

        if (strlen(input) == strlen(token) + 1) {
            sprintf(output, "%.2f", num1);
            printf("Result: %s\n", output);
        } else {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Invalid input.\n");
                continue;
            }

            operation = toupper(token[0]);
            num2 = strtod(token + 1, NULL);

            switch (operation) {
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
                    if (num2 == 0) {
                        printf("Error: Division by zero.\n");
                        continue;
                    }
                    result = num1 / num2;
                    break;
                case '^':
                    result = pow(num1, num2);
                    break;
                default:
                    printf("Error: Invalid operation.\n");
                    continue;
            }

            sprintf(output, "%.2f", result);
            printf("Result: %s\n", output);
        }
    }

    return 0;
}