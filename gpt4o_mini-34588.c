//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VARIABLES 26 // Supports variables from A to Z

typedef struct {
    char name;
    double value;
} Variable;

Variable variables[MAX_VARIABLES];

// Function to initialize variables
void init_variables() {
    for (int i = 0; i < MAX_VARIABLES; i++) {
        variables[i].name = 'A' + i;
        variables[i].value = 0.0;
    }
}

// Function to set a variable
void set_variable(char name, double value) {
    if (name >= 'A' && name <= 'Z') {
        variables[name - 'A'].value = value;
    }
}

// Function to get a variable
double get_variable(char name) {
    if (name >= 'A' && name <= 'Z') {
        return variables[name - 'A'].value;
    }
    return 0.0; // Return 0 if variable is invalid
}

// Function to perform calculations
double calculate(char operator, double x, double y) {
    switch (operator) {
        case '+': return x + y;
        case '-': return x - y;
        case '*': return x * y;
        case '/': return (y != 0) ? (x / y) : 0.0;
        case '^': return pow(x, y);
        case 's': return sin(x);
        case 'c': return cos(x);
        case 't': return tan(x);
        case 'l': return log(x);
        case 'e': return exp(x);
        default: return 0.0;
    }
}

// Function to display variable values
void display_variables() {
    printf("Current Variable Values:\n");
    for (int i = 0; i < MAX_VARIABLES; i++) {
        if (variables[i].value != 0) {
            printf("Variable %c: %f\n", variables[i].name, variables[i].value);
        }
    }
}

// Main calculator function
void calculator() {
    char choice;
    double num1, num2;
    char var_name;

    while (1) {
        printf("\nScientific Calculator Menu:\n");
        printf("1. Set Variable\n");
        printf("2. Perform Operation\n");
        printf("3. Display Variables\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        choice = getchar();
        getchar(); // consume newline

        switch (choice) {
            case '1':
                printf("Enter variable name (A-Z): ");
                scanf(" %c", &var_name);
                printf("Enter value for %c: ", var_name);
                scanf("%lf", &num1);
                set_variable(var_name, num1);
                break;
            case '2':
                printf("Enter first number (or variable name): ");
                scanf(" %c", &var_name);
                if (var_name >= 'A' && var_name <= 'Z') {
                    num1 = get_variable(var_name);
                } else {
                    ungetc(var_name, stdin); // return character to input
                    scanf("%lf", &num1);
                }

                printf("Enter an operator (+, -, *, /, ^, s(sin), c(cos), t(tan), l(log), e(exp)): ");
                char operator;
                scanf(" %c", &operator);

                if (operator == 's' || operator == 'c' || operator == 't' || operator == 'l' || operator == 'e') {
                    num2 = calculate(operator, num1, 0);
                    printf("Result: %f\n", num2);
                } else {
                    printf("Enter second number (or variable name): ");
                    scanf(" %c", &var_name);
                    if (var_name >= 'A' && var_name <= 'Z') {
                        num2 = get_variable(var_name);
                    } else {
                        ungetc(var_name, stdin); // return character to input
                        scanf("%lf", &num2);
                    }
                    num2 = calculate(operator, num1, num2);
                    printf("Result: %f\n", num2);
                }
                break;
            case '3':
                display_variables();
                break;
            case '4':
                printf("Exiting the calculator.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    init_variables(); // Initialize variable storage
    calculator();     // Start calculator
    return 0;
}