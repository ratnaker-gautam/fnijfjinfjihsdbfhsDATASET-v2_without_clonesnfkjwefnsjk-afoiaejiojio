//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 100
#define MAX_NUM 1000

// Function to remove leading whitespace
void remove_leading_whitespace(char* str) {
    int i = 0;
    while (isspace(str[i]) && str[i]!= '\0') {
        i++;
    }
    strcpy(str, &str[i]);
}

// Function to evaluate expression
int evaluate_expression(char* str) {
    double num1, num2;
    int operator;
    remove_leading_whitespace(str);
    if (str[0] == '\0') {
        return 0;
    }
    if (isdigit(str[0])) {
        num1 = atof(str);
        return num1;
    }
    if (strlen(str) > 1 && str[0] == '-' && isdigit(str[1])) {
        num1 = -atoi(&str[1]);
        return num1;
    }
    if (strlen(str) > 1 && isdigit(str[0]) && isdigit(str[1])) {
        num1 = atoi(str);
        return num1;
    }
    operator = str[0];
    if (strlen(str) > 1) {
        num1 = atof(str + 1);
    } else {
        num1 = 0;
    }
    switch (operator) {
        case '+':
            return num1;
        case '-':
            return -num1;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 == 0) {
                printf("Error: Division by zero\n");
                return 0;
            }
            return num1 / num2;
        case '^':
            return pow(num1, num2);
        default:
            printf("Error: Invalid operator\n");
            return 0;
    }
}

// Function to print prompt
void print_prompt() {
    printf("Enter expression: ");
}

// Function to print result
void print_result(int result) {
    if (result == 0) {
        printf("Result: 0\n");
    } else {
        printf("Result: %d\n", result);
    }
}

// Function to clear screen
void clear_screen() {
    system("clear");
}

// Function to main loop
void main_loop() {
    char input[MAX_SIZE];
    int result;
    clear_screen();
    print_prompt();
    fgets(input, MAX_SIZE, stdin);
    result = evaluate_expression(input);
    print_result(result);
    main_loop();
}

// Main function
int main() {
    main_loop();
    return 0;
}