//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MAX_OUTPUT_LENGTH 200

char input_buffer[MAX_INPUT_LENGTH + 1]; // +1 for null terminator
char output_buffer[MAX_OUTPUT_LENGTH + 1]; // +1 for null terminator

void clear_input_buffer() {
    memset(input_buffer, 0, MAX_INPUT_LENGTH + 1);
}

void clear_output_buffer() {
    memset(output_buffer, 0, MAX_OUTPUT_LENGTH + 1);
}

int is_input_buffer_empty() {
    return input_buffer[0] == 0;
}

void append_to_input_buffer(char c) {
    if (strlen(input_buffer) >= MAX_INPUT_LENGTH) {
        printf("Error: Input buffer overflow.\n");
        exit(EXIT_FAILURE);
    }
    strcat(input_buffer, &c);
}

void append_to_output_buffer(char c) {
    if (strlen(output_buffer) >= MAX_OUTPUT_LENGTH) {
        printf("Error: Output buffer overflow.\n");
        exit(EXIT_FAILURE);
    }
    strcat(output_buffer, &c);
}

void print_input_buffer() {
    printf("Input buffer: %s\n", input_buffer);
}

void print_output_buffer() {
    printf("Output buffer: %s\n", output_buffer);
}

int evaluate_expression(char *expression) {
    int result = 0;
    char *token = strtok(expression, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            result += atoi(token);
        } else if (strcmp(token, "+") == 0) {
            result += evaluate_expression(token + 1);
        } else if (strcmp(token, "-") == 0) {
            result -= evaluate_expression(token + 1);
        } else if (strcmp(token, "*") == 0) {
            result *= evaluate_expression(token + 1);
        } else if (strcmp(token, "/") == 0) {
            result /= evaluate_expression(token + 1);
        } else if (strcmp(token, "sin") == 0) {
            result = sin(evaluate_expression(token + 1));
        } else if (strcmp(token, "cos") == 0) {
            result = cos(evaluate_expression(token + 1));
        } else if (strcmp(token, "tan") == 0) {
            result = tan(evaluate_expression(token + 1));
        } else if (strcmp(token, "sqrt") == 0) {
            result = sqrt(evaluate_expression(token + 1));
        } else if (strcmp(token, "abs") == 0) {
            result = abs(evaluate_expression(token + 1));
        }
        token = strtok(NULL, " ");
    }
    return result;
}

int main() {
    printf("Enter an expression: ");
    fgets(input_buffer, MAX_INPUT_LENGTH + 1, stdin);
    clear_output_buffer();
    int result = evaluate_expression(input_buffer);
    sprintf(output_buffer, "Result: %d\n", result);
    print_input_buffer();
    print_output_buffer();
    return 0;
}