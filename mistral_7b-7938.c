//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_LENGTH 10
#define GRID_SIZE 16
#define HIDDEN_CHAR '_'

typedef struct {
    char password[PASSWORD_LENGTH];
    char grid[GRID_SIZE];
    int x, y;
} Calculator;

void hide_numbers(Calculator *calculator) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        calculator->grid[i] = HIDDEN_CHAR;
        if (i % 4 == 0) {
            calculator->grid[i] = '\n';
        }
    }

    int numbers[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0};
    for (i = 0; i < 10; i++) {
        do {
            calculator->x = rand() % 4;
            calculator->y = rand() % 4;
        } while (calculator->grid[calculator->y * 4 + calculator->x] != HIDDEN_CHAR);

        calculator->grid[calculator->y * 4 + calculator->x] = numbers[i] + '0';
    }
}

void print_grid(Calculator calculator) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            printf("%c ", calculator.grid[i * 4 + j]);
        }
        printf("\n");
    }
}

void get_password(Calculator *calculator) {
    printf("Enter the password:\n");
    fgets(calculator->password, PASSWORD_LENGTH, stdin);
    calculator->password[PASSWORD_LENGTH - 1] = '\0'; // remove newline character
}

int check_password(Calculator calculator) {
    char input[PASSWORD_LENGTH];
    int result = 0;

    printf("Enter the password to unlock calculator:\n");
    fgets(input, PASSWORD_LENGTH, stdin);
    input[PASSWORD_LENGTH - 1] = '\0'; // remove newline character

    result = strcmp(calculator.password, input);
    return result;
}

int main() {
    Calculator calculator;
    int password_correct = 0;

    hide_numbers(&calculator);
    print_grid(calculator);

    get_password(&calculator);
    password_correct = check_password(calculator);

    if (!password_correct) {
        printf("Incorrect password. Exiting...\n");
        return 1;
    }

    int num1, num2, result;
    char operation;

    printf("Enter the first number:\n");
    scanf("%d", &num1);

    printf("Enter the second number:\n");
    scanf("%d", &num2);

    printf("Enter the operation (+, -, *, /):\n");
    scanf(" %c", &operation);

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
                printf("Cannot divide by zero.\n");
                return 1;
            }
            result = num1 / num2;
            break;
        default:
            printf("Invalid operation.\n");
            return 1;
    }

    printf("Result: %d\n", result);

    return 0;
}