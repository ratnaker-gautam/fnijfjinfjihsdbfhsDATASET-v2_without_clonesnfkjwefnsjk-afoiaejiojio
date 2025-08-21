//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EXPRESSION_LENGTH 256

void prompt();
void evaluate_expression(const char *expression);
double calculate(double num1, double num2, char operator);
int precedence(char operator);
double apply_operator(double b, double a, char operator);

int main() {
    char expression[MAX_EXPRESSION_LENGTH];

    printf("Welcome to the Future-Proof Scientific Calculator!\n");
    printf("You can perform calculations with +, -, *, /, ^ (power), and use parentheses.\n");
    printf("Please enter your expression (or type 'exit' to quit):\n");

    while (1) {
        prompt();
        if (fgets(expression, sizeof(expression), stdin) == NULL) {
            break;
        }

        // Remove trailing newline character
        expression[strcspn(expression, "\n")] = 0;

        if (strcmp(expression, "exit") == 0) {
            break;
        }

        evaluate_expression(expression);
    }

    printf("Thank you for using the calculator!\n");
    return 0;
}

void prompt() {
    printf("> ");
}

double calculate(double num1, double num2, char operator) {
    switch (operator) {
    case '+':
        return num1 + num2;
    case '-':
        return num1 - num2;
    case '*':
        return num1 * num2;
    case '/':
        if (num2 != 0) {
            return num1 / num2;
        } else {
            printf("Error: Division by zero.\n");
            exit(EXIT_FAILURE);
        }
    case '^':
        return pow(num1, num2);
    default:
        printf("Error: Unsupported operator %c.\n", operator);
        exit(EXIT_FAILURE);
    }
}

int precedence(char operator) {
    if (operator == '+' || operator == '-') {
        return 1;
    } else if (operator == '*' || operator == '/') {
        return 2;
    } else if (operator == '^') {
        return 3;
    }
    return 0;
}

double apply_operator(double b, double a, char operator) {
    return calculate(a, b, operator);
}

void evaluate_expression(const char *expression) {
    double values[MAX_EXPRESSION_LENGTH];
    char operators[MAX_EXPRESSION_LENGTH];
    int value_index = 0;
    int operator_index = 0;

    for (int i = 0; expression[i] != '\0'; i++) {
        if (isspace(expression[i])) continue;

        if (isdigit(expression[i])) {
            double value = 0;

            while (isdigit(expression[i]) || expression[i] == '.') {
                if (expression[i] == '.') {
                    double fraction = 0.1;
                    i++;
                    while (isdigit(expression[i])) {
                        value += (expression[i] - '0') * fraction;
                        fraction *= 0.1;
                        i++;
                    }
                } else {
                    value = value * 10 + (expression[i] - '0');
                    i++;
                }
            }

            values[value_index++] = value;
            i--; // adjust for the next iteration
        } else if (expression[i] == '(') {
            operators[operator_index++] = expression[i];
        } else if (expression[i] == ')') {
            while (operator_index && operators[operator_index - 1] != '(') {
                double b = values[--value_index];
                double a = values[--value_index];
                char operator = operators[--operator_index];
                values[value_index++] = apply_operator(b, a, operator);
            }
            operator_index--; // pop the '('
        } else {
            while (operator_index && precedence(operators[operator_index - 1]) >= precedence(expression[i])) {
                double b = values[--value_index];
                double a = values[--value_index];
                char operator = operators[--operator_index];
                values[value_index++] = apply_operator(b, a, operator);
            }
            operators[operator_index++] = expression[i];
        }
    }

    while (operator_index) {
        double b = values[--value_index];
        double a = values[--value_index];
        char operator = operators[--operator_index];
        values[value_index++] = apply_operator(b, a, operator);
    }

    printf("Result: %.10f\n", values[0]);
}