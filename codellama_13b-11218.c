//Code Llama-13B DATASET v1.0 Category: Arithmetic ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to perform arithmetic operations
void perform_arithmetic_operations(int x, int y, char op) {
    switch (op) {
        case '+':
            printf("%d + %d = %d\n", x, y, x + y);
            break;
        case '-':
            printf("%d - %d = %d\n", x, y, x - y);
            break;
        case '*':
            printf("%d * %d = %d\n", x, y, x * y);
            break;
        case '/':
            if (y == 0) {
                printf("Division by zero is not allowed.\n");
                break;
            }
            printf("%d / %d = %d\n", x, y, x / y);
            break;
        default:
            printf("Invalid operation.\n");
    }
}

// Function to check if the input is valid
int check_input(char* str) {
    if (strlen(str) != 3) {
        return 0;
    }

    if (!isdigit(str[0]) || !isdigit(str[1]) || !isdigit(str[2])) {
        return 0;
    }

    return 1;
}

int main() {
    char str[3];

    while (1) {
        printf("Enter an arithmetic operation: ");
        fgets(str, 3, stdin);

        if (!check_input(str)) {
            printf("Invalid input.\n");
            continue;
        }

        perform_arithmetic_operations(str[0] - '0', str[2] - '0', str[1]);
    }

    return 0;
}