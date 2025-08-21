//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MAX_HISTORY 10

char input[MAX_LENGTH];
char history[MAX_HISTORY][MAX_LENGTH];
int history_index;

void print_usage() {
    printf("Usage: [number] [operator] [number]\n");
    printf("Operators: + - * /\n");
}

int main() {
    history_index = 0;

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        // Check if input is empty
        if (input[0] == '\0') {
            continue;
        }

        char *token = strtok(input, " ");
        if (token == NULL) {
            print_usage();
            continue;
        }

        double num1 = atof(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            print_usage();
            continue;
        }

        char op = token[0];
        token = strtok(NULL, " ");
        if (token == NULL) {
            print_usage();
            continue;
        }

        double num2 = atof(token);

        switch (op) {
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
                    printf("Division by zero is not allowed.\n");
                } else {
                    printf("%.2f / %.2f = %.2f\n", num1, num2, num1 / num2);
                }
                break;
            default:
                print_usage();
        }

        strcpy(history[history_index], input);
        history_index = (history_index + 1) % MAX_HISTORY;
    }

    return 0;
}