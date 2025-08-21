//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function prototypes
void display_welcome();
void get_input();
void perform_calculation(char operator, double num1, double num2);
void display_result(double result);
void show_menu();
int is_operator(char c);

int main() {
    display_welcome();
    get_input();
    return 0;
}

void display_welcome() {
    printf("*******************************************\n");
    printf("*  Welcome to the Cyberpunk Science Calc  *\n");
    printf("*******************************************\n");
    printf("Initializing...  Loading Neon Functions...\n");
    printf("Navigate through the neon-lit matrix of calculations.\n");
    printf("\n");
}

void get_input() {
    double num1, num2;
    char operator;
    char mode[10];

    while (1) {
        printf("Enter your command (or 'exit' to leave): ");
        printf("\n> ");
        fgets(mode, sizeof(mode), stdin);
        if (strncmp(mode, "exit", 4) == 0) {
            printf("Powering down... Until next time, user.\n");
            break;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);
        printf("Enter an operator (+, -, *, /, ^): ");
        scanf(" %c", &operator);
        printf("Enter second number: ");
        scanf("%lf", &num2);
        perform_calculation(operator, num1, num2);
        getchar();  // To consume the newline character left by scanf
    }
}

void perform_calculation(char operator, double num1, double num2) {
    double result;

    switch (operator) {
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
            if (num2 != 0) {
                result = num1 / num2;
            } else {
                printf("Error: Division by zero! Rerouting...\n");
                return;
            }
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Error: Unknown operation in the matrix.\n");
            return;
    }

    display_result(result);
}

void display_result(double result) {
    printf("************************************************\n");
    printf("*       Result in the Cybernetic Realm:        *\n");
    printf("*                %.2lf                          *\n", result);
    printf("************************************************\n\n");
}

int is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}